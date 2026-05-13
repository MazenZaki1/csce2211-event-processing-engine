#include <cassert>
#include <iostream>

#include "EventAnalyticsApp.h"

int main() {
    EventAnalyticsApp app;

    assert(app.addEvent(1, EventType::LOGIN, 10));
    assert(app.addEvent(2, EventType::ERROR, 11));
    assert(app.addEvent(3, EventType::PAYMENT, 12));
    assert(!app.addEvent(1, EventType::REFUND, 99));

    int processed = app.processAll();
    assert(processed == 6);

    SummaryData s = app.getSummary(3);
    assert(s.processedCount == 2);
    assert(s.failedCount == 1);
    assert(s.pendingCount == 0);
    assert(s.deadLetterEvents.size() == 1);
    assert(s.deadLetterEvents[0].eventId == 2);
    assert(s.deadLetterEvents[0].eventType == EventType::ERROR);

    int errorFreq = 0;
    for (int i = 0; i < static_cast<int>(s.frequencies.size()); i++) {
        if (s.frequencies[i].eventType == "ERROR") {
            errorFreq = s.frequencies[i].frequency;
        }
    }
    assert(errorFreq == 0);

    app.reset();
    s = app.getSummary(3);
    assert(s.processedCount == 0);
    assert(s.pendingCount == 0);
    assert(s.failedCount == 0);
    assert(s.frequencies.empty());
    assert(s.timeline.empty());
    assert(s.deadLetterEvents.empty());

    std::cout << "EventAnalyticsApp retry/DLQ/reset tests passed.\n";
    return 0;
}
