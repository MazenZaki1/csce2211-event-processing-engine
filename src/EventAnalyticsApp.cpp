#include "EventAnalyticsApp.h"

#include <algorithm>

#include "TopKHeap.h"

std::string eventTypeToString(EventType type) {
    switch (type) {
        case EventType::SECURITY_ALERT:
            return "SECURITY_ALERT";
        case EventType::LOGIN:
            return "LOGIN";
        case EventType::PAYMENT:
            return "PAYMENT";
        case EventType::REFUND:
            return "REFUND";
        case EventType::ERROR:
            return "ERROR";
        case EventType::SIGNUP:
            return "SIGNUP";
        case EventType::CART_ADD:
            return "CART_ADD";
        case EventType::PAGE_VIEW:
            return "PAGE_VIEW";
        case EventType::LOGOUT:
            return "LOGOUT";
        case EventType::SEARCH:
            return "SEARCH";
        default:
            return "UNKNOWN";
    }
}

std::string toUpperCopy(const std::string& text) {
    std::string upper = text;
    for (int i = 0; i < static_cast<int>(upper.size()); i++) {
        char c = upper[i];
        if (c >= 'a' && c <= 'z') {
            upper[i] = static_cast<char>(c - ('a' - 'A'));
        }
    }
    return upper;
}

bool parseEventType(const std::string& text, EventType& outType) {
    std::string normalized = toUpperCopy(text);

    if (normalized == "LOGIN") {
        outType = EventType::LOGIN;
        return true;
    }
    if (normalized == "SECURITY_ALERT") {
        outType = EventType::SECURITY_ALERT;
        return true;
    }
    if (normalized == "PAYMENT") {
        outType = EventType::PAYMENT;
        return true;
    }
    if (normalized == "REFUND") {
        outType = EventType::REFUND;
        return true;
    }
    if (normalized == "ERROR") {
        outType = EventType::ERROR;
        return true;
    }
    if (normalized == "SIGNUP") {
        outType = EventType::SIGNUP;
        return true;
    }
    if (normalized == "CART_ADD") {
        outType = EventType::CART_ADD;
        return true;
    }
    if (normalized == "PAGE_VIEW") {
        outType = EventType::PAGE_VIEW;
        return true;
    }
    if (normalized == "LOGOUT") {
        outType = EventType::LOGOUT;
        return true;
    }
    if (normalized == "SEARCH") {
        outType = EventType::SEARCH;
        return true;
    }
    if (normalized == "UNKNOWN") {
        outType = EventType::UNKNOWN;
        return true;
    }

    return false;
}

EventAnalyticsApp::EventAnalyticsApp() : queue(), processedCount(0), maxRetries(3) {}

bool EventAnalyticsApp::addEvent(int eventId, EventType type, long long timestamp) {
    if (hasSeenEventId(eventId)) {
        return false;
    }

    Event event(eventId, type, timestamp);
    queue.enqueue(event);
    seenEventIds.push_back(eventId);
    appendHistory(false, event, false);
    return true;
}

bool EventAnalyticsApp::processOne() {
    Event current;
    if (!queue.dequeue(current)) {
        return false;
    }

    if (shouldFailProcessing(current)) {
        int retryIndex = findRetryIndexByEventId(current.eventId);
        if (retryIndex == -1) {
            retryAttemptsByEventId.push_back(std::make_pair(current.eventId, 1));
            retryIndex = static_cast<int>(retryAttemptsByEventId.size()) - 1;
        } else {
            retryAttemptsByEventId[retryIndex].second++;
        }

        if (retryAttemptsByEventId[retryIndex].second <= maxRetries) {
            queue.enqueue(current);
        } else {
            deadLetterQueue.push_back(current);
            appendHistory(false, current, true);
        }
        return true;
    }

    frequencies.increment(eventTypeToString(current.eventType));
    processedCount++;
    appendHistory(true, current, false);
    return true;
}

int EventAnalyticsApp::processN(int count) {
    if (count <= 0) {
        return 0;
    }

    int processedNow = 0;
    while (processedNow < count && processOne()) {
        processedNow++;
    }
    return processedNow;
}

int EventAnalyticsApp::processAll() {
    int processedNow = 0;
    while (processOne()) {
        processedNow++;
    }
    return processedNow;
}

void EventAnalyticsApp::reset() {
    queue.clear();
    frequencies.clear();
    processedCount = 0;
    history.clear();
    deadLetterQueue.clear();
    retryAttemptsByEventId.clear();
    seenEventIds.clear();
}

int EventAnalyticsApp::getPendingEvents() const {
    return queue.size();
}

int EventAnalyticsApp::getProcessedCount() const {
    return processedCount;
}

SummaryData EventAnalyticsApp::getSummary(int topK) const {
    SummaryData summary;
    summary.processedCount = processedCount;
    summary.pendingCount = queue.size();
    summary.failedCount = static_cast<int>(deadLetterQueue.size());
    summary.mostFrequent = frequencies.getMostFrequent();
    summary.timeline = history;
    summary.deadLetterEvents = deadLetterQueue;

    int uniqueTypes = frequencies.getUniqueEventCount();
    if (uniqueTypes == 0) {
        return summary;
    }

    std::string* keys = new std::string[uniqueTypes];
    int* values = new int[uniqueTypes];
    int extractedCount = 0;
    frequencies.getAll(keys, values, extractedCount);

    summary.frequencies.reserve(extractedCount);
    for (int i = 0; i < extractedCount; i++) {
        FrequencyEntry entry;
        entry.eventType = keys[i];
        entry.frequency = values[i];
        summary.frequencies.push_back(entry);
    }

    std::sort(summary.frequencies.begin(), summary.frequencies.end(),
              [](const FrequencyEntry& a, const FrequencyEntry& b) {
                  if (a.frequency != b.frequency) {
                      return a.frequency > b.frequency;
                  }
                  return a.eventType < b.eventType;
              });

    TopKHeap heap(topK);
    for (int i = 0; i < extractedCount; i++) {
        heap.push(keys[i], values[i]);
    }
    summary.topK = heap.getTopK();

    delete[] keys;
    delete[] values;

    return summary;
}

void EventAnalyticsApp::appendHistory(bool isProcessed, const Event& event, bool isFailed) {
    TimelineEntry entry;
    entry.isProcessed = isProcessed;
    entry.isFailed = isFailed;
    entry.event = event;
    history.push_back(entry);
}

bool EventAnalyticsApp::shouldFailProcessing(const Event& event) const {
    return event.eventType == EventType::ERROR;
}

int EventAnalyticsApp::findRetryIndexByEventId(int eventId) const {
    for (int i = 0; i < static_cast<int>(retryAttemptsByEventId.size()); i++) {
        if (retryAttemptsByEventId[i].first == eventId) {
            return i;
        }
    }
    return -1;
}

bool EventAnalyticsApp::hasSeenEventId(int eventId) const {
    for (int i = 0; i < static_cast<int>(seenEventIds.size()); i++) {
        if (seenEventIds[i] == eventId) {
            return true;
        }
    }
    return false;
}
