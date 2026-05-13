#include "EventQueue.h"

EventQueue::EventQueue(int initialCapacity)
    : blocks(nullptr),
      blockCount(0),
      blockPointerCapacity(0),
      count(0),
      maxCapacity(0) {
    if (initialCapacity < 1) {
        initialCapacity = 1;
    }

    int requiredBlocks = (initialCapacity + CHUNK_SIZE - 1) / CHUNK_SIZE;
    blockPointerCapacity = requiredBlocks;
    blocks = new Event*[blockPointerCapacity];

    for (int i = 0; i < requiredBlocks; i++) {
        blocks[i] = new Event[CHUNK_SIZE];
        blockCount++;
        maxCapacity += CHUNK_SIZE;
    }
}

EventQueue::~EventQueue() {
    for (int i = 0; i < blockCount; i++) {
        delete[] blocks[i];
    }
    delete[] blocks;
}

int EventQueue::getTypePriority(EventType type) const {
    switch (type) {
        case EventType::SECURITY_ALERT:
            return 11;
        case EventType::PAYMENT:
            return 10;
        case EventType::REFUND:
            return 9;
        case EventType::ERROR:
            return 8;
        case EventType::LOGIN:
            return 7;
        case EventType::SIGNUP:
            return 6;
        case EventType::LOGOUT:
            return 5;
        case EventType::CART_ADD:
            return 4;
        case EventType::SEARCH:
            return 3;
        case EventType::PAGE_VIEW:
            return 2;
        default:
            return 1;
    }
}

bool EventQueue::hasHigherPriority(const Event& a, const Event& b) const {
    int aPriority = getTypePriority(a.eventType);
    int bPriority = getTypePriority(b.eventType);

    if (aPriority != bPriority) {
        return aPriority > bPriority;
    }
    if (a.timestamp != b.timestamp) {
        return a.timestamp < b.timestamp;
    }
    return a.eventId < b.eventId;
}

Event& EventQueue::elementAt(int index) { // we use it to understand where that event is
    int blockIndex = index / CHUNK_SIZE;
    int offset = index % CHUNK_SIZE;
    return blocks[blockIndex][offset];
}

const Event& EventQueue::elementAt(int index) const { 
    int blockIndex = index / CHUNK_SIZE;
    int offset = index % CHUNK_SIZE;
    return blocks[blockIndex][offset];
}

bool EventQueue::growBlockPointerArray() {
    int newPointerCapacity = (blockPointerCapacity < 1) ? 1 : blockPointerCapacity * 2;
    Event** newBlocks = new Event*[newPointerCapacity];

    for (int i = 0; i < blockCount; i++) {
        newBlocks[i] = blocks[i];
    }

    delete[] blocks;
    blocks = newBlocks;
    blockPointerCapacity = newPointerCapacity;
    return true;
}

bool EventQueue::addBlock() {
    if (blockCount == blockPointerCapacity) {
        if (!growBlockPointerArray()) {
            return false;
        }
    }

    blocks[blockCount] = new Event[CHUNK_SIZE];
    blockCount++;
    maxCapacity += CHUNK_SIZE;
    return true;
}

void EventQueue::swapEvents(int i, int j) {
    Event temp = elementAt(i);
    elementAt(i) = elementAt(j);
    elementAt(j) = temp;
}

void EventQueue::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (!hasHigherPriority(elementAt(index), elementAt(parent))) {
            break;
        }
        swapEvents(index, parent);
        index = parent;
    }
}

void EventQueue::heapifyDown(int index) {
    while (true) {
        int left = (2 * index) + 1;
        int right = (2 * index) + 2;
        int highest = index;

        if (left < count && hasHigherPriority(elementAt(left), elementAt(highest))) {
            highest = left;
        }
        if (right < count && hasHigherPriority(elementAt(right), elementAt(highest))) {
            highest = right;
        }

        if (highest == index) {
            break;
        }

        swapEvents(index, highest);
        index = highest;
    }
}

bool EventQueue::enqueue(const Event& event) {
    if (count == maxCapacity) {
        if (!addBlock()) {
            return false;
        }
    }

    elementAt(count) = event;
    heapifyUp(count);
    count++;
    return true;
}

bool EventQueue::dequeue(Event& outEvent) {
    if (isEmpty()) {
        return false;
    }

    outEvent = elementAt(0);
    count--;

    if (count > 0) {
        elementAt(0) = elementAt(count);
        heapifyDown(0);
    }

    return true;
}

bool EventQueue::front(Event& outEvent) const {
    if (isEmpty()) {
        return false;
    }

    outEvent = elementAt(0);
    return true;
}

bool EventQueue::isEmpty() const {
    return count == 0;
}

int EventQueue::size() const {
    return count;
}

int EventQueue::capacity() const {
    return maxCapacity;
}

int EventQueue::remaining() const {
    return maxCapacity - count;
}

void EventQueue::clear() {
    count = 0;
}

bool EventQueue::resize(int newCapacity) {
    if (newCapacity < count || newCapacity < 1) {
        return false;
    }

    while (maxCapacity < newCapacity) {
        if (!addBlock()) {
            return false;
        }
    }

    return true;
}
