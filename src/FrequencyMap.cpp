#include "FrequencyMap.h"

// Constructor
FrequencyMap::FrequencyMap(int cap) {
    capacity = cap;
    size = 0;

    table = new Node*[capacity];
    for (int i = 0; i < capacity; i++) {
        table[i] = nullptr;
    }
}

// Destructor
FrequencyMap::~FrequencyMap() {
    for (int i = 0; i < capacity; i++) {
        Node* curr = table[i];
        while (curr) {
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
    delete[] table;
}

// Simple hash function
int FrequencyMap::hash(const std::string& key) const {
    int hashValue = 0;
    for (char c : key) {
        hashValue = (hashValue * 31 + c) % capacity;
    }
    return hashValue;
}

// Increment frequency
void FrequencyMap::increment(const std::string& eventType) {
    int index = hash(eventType);
    Node* curr = table[index];

    while (curr) {
        if (curr->key == eventType) {
            curr->value++;
            return;
        }
        curr = curr->next;
    }

    // Not found → insert new node at head
    Node* newNode = new Node(eventType, 1);
    newNode->next = table[index];
    table[index] = newNode;

    size++;
}

// Get frequency
int FrequencyMap::getFrequency(const std::string& eventType) const {
    int index = hash(eventType);
    Node* curr = table[index];

    while (curr) {
        if (curr->key == eventType) {
            return curr->value;
        }
        curr = curr->next;
    }

    return 0;
}

// Unique keys
int FrequencyMap::getUniqueEventCount() const {
    return size;
}

// Most frequent
std::string FrequencyMap::getMostFrequent() const {
    int maxFreq = -1;
    std::string result = "";

    for (int i = 0; i < capacity; i++) {
        Node* curr = table[i];
        while (curr) {
            if (curr->value > maxFreq) {
                maxFreq = curr->value;
                result = curr->key;
            }
            curr = curr->next;
        }
    }

    return result;
}

void FrequencyMap::clear() {
    for (int i = 0; i < capacity; i++) {
        Node* curr = table[i];
        while (curr) {
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
        table[i] = nullptr;
    }
    size = 0;
}

// Extract all data (for testing / heap)
void FrequencyMap::getAll(std::string keys[], int values[], int& count) const {
    count = 0;

    for (int i = 0; i < capacity; i++) {
        Node* curr = table[i];
        while (curr) {
            keys[count] = curr->key;
            values[count] = curr->value;
            count++;
            curr = curr->next;
        }
    }
}
