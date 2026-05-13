#ifndef EVENT_API_CONTROLLER_H
#define EVENT_API_CONTROLLER_H

#include <string>

#include "EventAnalyticsApp.h"

struct HttpResult {
    int statusCode;
    std::string statusText;
    std::string body;
};

class EventApiController {
public:
    EventApiController();

    HttpResult handle(const std::string& method, const std::string& path, const std::string& body);

private:
    EventAnalyticsApp app;

    bool extractJsonString(const std::string& body, const std::string& key, std::string& out) const;
    bool extractJsonInt(const std::string& body, const std::string& key, int& out) const;
    bool extractJsonLongLong(const std::string& body, const std::string& key, long long& out) const;

    std::string jsonEscape(const std::string& text) const;
    std::string buildSummaryJson(const SummaryData& summary) const;
};

#endif
