#ifndef EVENT_H
#define EVENT_H
// We define how each event looks like where each event occuring in the system will
// have its own id, the type of the event and the timestamp of when it occured.

enum class EventType {
	UNKNOWN,
	SECURITY_ALERT,
	LOGIN,
	PAYMENT,
	REFUND,
	ERROR,
	SIGNUP,
	CART_ADD,
	PAGE_VIEW,
	LOGOUT,
	SEARCH
};

struct Event {
	int eventId;
	EventType eventType;
	long long timestamp;

	Event() : eventId(0), eventType(EventType::UNKNOWN), timestamp(0) {} // the default constructer of an event

	Event(int id, EventType type, long long ts = 0) // the parameterized constructor
		: eventId(id), eventType(type), timestamp(ts) {}
};

#endif
