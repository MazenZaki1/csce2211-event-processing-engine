#ifndef EVENT_QUEUE_H
#define EVENT_QUEUE_H

#include "Event.h"
// This file is where we initialize all the functions we will have in our class EventQueue and the private members of the class.

class EventQueue {
public:
	static const int CHUNK_SIZE = 256;

	explicit EventQueue(int initialCapacity = CHUNK_SIZE);
	~EventQueue();

	EventQueue(const EventQueue&) = delete;
	EventQueue& operator=(const EventQueue&) = delete;

	bool enqueue(const Event& event);
	bool dequeue(Event& outEvent);
	bool front(Event& outEvent) const;

	bool isEmpty() const;
	int size() const;
	int capacity() const;
	int remaining() const;
	void clear();

private:
	Event** blocks;
	int blockCount;
	int blockPointerCapacity;
	int count;
	int maxCapacity;

	int getTypePriority(EventType type) const;
	bool hasHigherPriority(const Event& a, const Event& b) const;
	Event& elementAt(int index);
	const Event& elementAt(int index) const;
	bool addBlock();
	bool growBlockPointerArray();
	void swapEvents(int i, int j);
	void heapifyUp(int index);
	void heapifyDown(int index);
	bool resize(int newCapacity);
};

#endif
