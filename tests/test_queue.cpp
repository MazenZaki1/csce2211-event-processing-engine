#include <cassert>
#include <iostream>

#include "EventQueue.h"

int main() {
	EventQueue queue(2);

	assert(queue.isEmpty());
	assert(queue.size() == 0);

	assert(queue.enqueue(Event(101, EventType::LOGIN, 1)));
	assert(queue.enqueue(Event(102, EventType::PAYMENT, 2)));
	assert(queue.enqueue(Event(103, EventType::LOGOUT, 3)));
	assert(queue.enqueue(Event(104, EventType::PAYMENT, 1)));
	assert(queue.enqueue(Event(105, EventType::PAYMENT, 1)));
	assert(queue.enqueue(Event(106, EventType::SECURITY_ALERT, 7)));
	assert(queue.enqueue(Event(107, EventType::PAGE_VIEW, 1)));
	assert(queue.enqueue(Event(108, EventType::REFUND, 4)));
	assert(queue.enqueue(Event(109, EventType::ERROR, 2)));
	assert(queue.enqueue(Event(110, EventType::SIGNUP, 3)));
	assert(queue.enqueue(Event(111, EventType::CART_ADD, 6)));

	assert(queue.size() == 11);
	assert(queue.capacity() >= 11);

	Event frontEvent;
	assert(queue.front(frontEvent));
	assert(frontEvent.eventId == 106);

	Event out;
	assert(queue.dequeue(out));
	assert(out.eventId == 106);

	assert(queue.dequeue(out));
	assert(out.eventId == 104);

	assert(queue.dequeue(out));
	assert(out.eventId == 105);

	assert(queue.dequeue(out));
	assert(out.eventId == 102);

	assert(queue.dequeue(out));
	assert(out.eventId == 108);

	assert(queue.dequeue(out));
	assert(out.eventId == 109);

	assert(queue.dequeue(out));
	assert(out.eventId == 101);

	assert(queue.dequeue(out));
	assert(out.eventId == 110);

	assert(queue.dequeue(out));
	assert(out.eventId == 103);

	assert(queue.dequeue(out));
	assert(out.eventId == 111);

	assert(queue.dequeue(out));
	assert(out.eventId == 107);

	assert(queue.isEmpty());
	assert(!queue.dequeue(out));

	std::cout << "Queue tests passed.\n";
	return 0;
}
