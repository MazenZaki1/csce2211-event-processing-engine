#ifndef EVENT_ANALYTICS_APP_H
#define EVENT_ANALYTICS_APP_H

#include <string>
#include <utility>
#include <vector>

#include "Event.h"
#include "EventQueue.h"
#include "FrequencyMap.h"

struct FrequencyEntry {
    std::string eventType;
    int frequency;
};

struct TimelineEntry {
    bool isProcessed;
    bool isFailed;
    Event event;
};

struct SummaryData {
    int processedCount;
    int pendingCount;
    int failedCount;
    std::vector<FrequencyEntry> frequencies;
    std::vector<std::pair<std::string, int>> topK;
    std::string mostFrequent;
    std::vector<TimelineEntry> timeline;
    std::vector<Event> deadLetterEvents;
};

std::string eventTypeToString(EventType type);
std::string toUpperCopy(const std::string& text);
bool parseEventType(const std::string& text, EventType& outType);

class EventAnalyticsApp {
public:
    EventAnalyticsApp();

    bool addEvent(int eventId, EventType type, long long timestamp);
    bool processOne();
    int processN(int count);
    int processAll();
    void reset();

    int getPendingEvents() const;
    int getProcessedCount() const;
    SummaryData getSummary(int topK = 3) const;

private:
    EventQueue queue;
    FrequencyMap frequencies;
    int processedCount;
    std::vector<TimelineEntry> history;
    std::vector<Event> deadLetterQueue;
    std::vector<std::pair<int, int>> retryAttemptsByEventId;
    std::vector<int> seenEventIds;
    int maxRetries;

    void appendHistory(bool isProcessed, const Event& event, bool isFailed = false);
    bool shouldFailProcessing(const Event& event) const;
    int findRetryIndexByEventId(int eventId) const;
    bool hasSeenEventId(int eventId) const;
};

#endif
