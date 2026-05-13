#include "EventApiController.h"

#include <sstream>

EventApiController::EventApiController() {}

bool EventApiController::extractJsonString(const std::string& body, const std::string& key, std::string& out) const {
    const std::string needle = "\"" + key + "\"";
    std::size_t keyPos = body.find(needle);
    if (keyPos == std::string::npos) {
        return false;
    }
    std::size_t colon = body.find(':', keyPos + needle.size());
    if (colon == std::string::npos) {
        return false;
    }
    std::size_t firstQuote = body.find('"', colon + 1);
    if (firstQuote == std::string::npos) {
        return false;
    }
    std::size_t secondQuote = body.find('"', firstQuote + 1);
    if (secondQuote == std::string::npos) {
        return false;
    }
    out = body.substr(firstQuote + 1, secondQuote - firstQuote - 1);
    return true;
}

bool EventApiController::extractJsonInt(const std::string& body, const std::string& key, int& out) const {
    const std::string needle = "\"" + key + "\"";
    std::size_t keyPos = body.find(needle);
    if (keyPos == std::string::npos) {
        return false;
    }
    std::size_t colon = body.find(':', keyPos + needle.size());
    if (colon == std::string::npos) {
        return false;
    }

    std::size_t start = colon + 1;
    while (start < body.size() && (body[start] == ' ' || body[start] == '\t')) {
        start++;
    }
    std::size_t end = start;
    if (end < body.size() && (body[end] == '-' || body[end] == '+')) {
        end++;
    }
    while (end < body.size() && body[end] >= '0' && body[end] <= '9') {
        end++;
    }
    if (end == start) {
        return false;
    }

    std::string numberText = body.substr(start, end - start);
    try {
        out = std::stoi(numberText);
    } catch (...) {
        return false;
    }
    return true;
}

bool EventApiController::extractJsonLongLong(const std::string& body, const std::string& key, long long& out) const {
    int intValue = 0;
    if (!extractJsonInt(body, key, intValue)) {
        return false;
    }
    out = static_cast<long long>(intValue);
    return true;
}

std::string EventApiController::jsonEscape(const std::string& text) const {
    std::string out;
    out.reserve(text.size());
    for (int i = 0; i < static_cast<int>(text.size()); i++) {
        char c = text[i];
        if (c == '\\' || c == '"') {
            out.push_back('\\');
        }
        out.push_back(c);
    }
    return out;
}

std::string EventApiController::buildSummaryJson(const SummaryData& summary) const {
    std::ostringstream os;
    os << "{";
    os << "\"processedCount\":" << summary.processedCount << ",";
    os << "\"pendingCount\":" << summary.pendingCount << ",";
    os << "\"failedCount\":" << summary.failedCount << ",";
    os << "\"mostFrequent\":\"" << jsonEscape(summary.mostFrequent) << "\",";

    os << "\"frequencies\":[";
    for (int i = 0; i < static_cast<int>(summary.frequencies.size()); i++) {
        if (i > 0) {
            os << ",";
        }
        os << "{\"type\":\"" << jsonEscape(summary.frequencies[i].eventType)
           << "\",\"count\":" << summary.frequencies[i].frequency << "}";
    }
    os << "],";

    os << "\"topK\":[";
    for (int i = 0; i < static_cast<int>(summary.topK.size()); i++) {
        if (i > 0) {
            os << ",";
        }
        os << "{\"type\":\"" << jsonEscape(summary.topK[i].first)
           << "\",\"count\":" << summary.topK[i].second << "}";
    }
    os << "],";

    os << "\"timeline\":[";
    for (int i = 0; i < static_cast<int>(summary.timeline.size()); i++) {
        if (i > 0) {
            os << ",";
        }
        std::string action = "ADDED";
        if (summary.timeline[i].isFailed) {
            action = "FAILED";
        } else if (summary.timeline[i].isProcessed) {
            action = "PROCESSED";
        }
        os << "{\"action\":\"" << action
           << "\",\"id\":" << summary.timeline[i].event.eventId
           << ",\"type\":\"" << jsonEscape(eventTypeToString(summary.timeline[i].event.eventType))
           << "\",\"timestamp\":" << summary.timeline[i].event.timestamp << "}";
    }
    os << "],";

    os << "\"deadLetters\":[";
    for (int i = 0; i < static_cast<int>(summary.deadLetterEvents.size()); i++) {
        if (i > 0) {
            os << ",";
        }
        const Event& ev = summary.deadLetterEvents[i];
        os << "{\"id\":" << ev.eventId
           << ",\"type\":\"" << jsonEscape(eventTypeToString(ev.eventType))
           << "\",\"timestamp\":" << ev.timestamp << "}";
    }
    os << "]";

    os << "}";
    return os.str();
}

HttpResult EventApiController::handle(const std::string& method, const std::string& path, const std::string& body) {
    if (method == "OPTIONS") {
        return {204, "No Content", ""};
    }

    if (method == "GET" && path == "/summary") {
        return {200, "OK", buildSummaryJson(app.getSummary(3))};
    }

    if (method == "POST" && path == "/event") {
        int id = 0;
        long long timestamp = 0;
        std::string typeText;

        if (!extractJsonInt(body, "id", id) || !extractJsonString(body, "type", typeText) ||
            !extractJsonLongLong(body, "timestamp", timestamp)) {
            return {400, "Bad Request", "{\"error\":\"Expected JSON with id,type,timestamp\"}"};
        }

        EventType type;
        if (!parseEventType(typeText, type)) {
            return {400, "Bad Request", "{\"error\":\"Unknown event type\"}"};
        }

        bool added = app.addEvent(id, type, timestamp);
        if (!added) {
            return {200, "OK", "{\"ok\":true,\"deduplicated\":true}"};
        }
        return {200, "OK", "{\"ok\":true,\"deduplicated\":false}"};
    }

    if (method == "POST" && path == "/process-one") {
        bool ok = app.processOne();
        return {200, "OK", std::string("{\"processed\":") + (ok ? "1" : "0") + "}"};
    }

    if (method == "POST" && path == "/process-all") {
        int processed = app.processAll();
        return {200, "OK", std::string("{\"processed\":") + std::to_string(processed) + "}"};
    }

    if (method == "POST" && path == "/process-n") {
        int count = 0;
        if (!extractJsonInt(body, "count", count) || count < 0) {
            return {400, "Bad Request", "{\"error\":\"Expected non-negative count\"}"};
        }
        int processed = app.processN(count);
        return {200, "OK", std::string("{\"processed\":") + std::to_string(processed) + "}"};
    }

    if (method == "POST" && path == "/reset") {
        app.reset();
        return {200, "OK", "{\"ok\":true}"};
    }

    return {404, "Not Found", "{\"error\":\"Route not found\"}"};
}
