#ifndef FREQUENCY_MAP_H
#define FREQUENCY_MAP_H

#include <string>

class FrequencyMap {
private:
    struct Node {
        std::string key;
        int value;
        Node* next;

        Node(const std::string& k, int v)
            : key(k), value(v), next(nullptr) {
        }
    };

    Node** table;      // array of linked lists
    int capacity;
    int size;

    // Hash function
    int hash(const std::string& key) const;

public:
    FrequencyMap(int cap = 101);  // prime size default
    ~FrequencyMap();

    void increment(const std::string& eventType);
    int getFrequency(const std::string& eventType) const;
    int getUniqueEventCount() const;

    std::string getMostFrequent() const;
    void clear();

    // For iteration (used in testing / heap)
    void getAll(std::string keys[], int values[], int& count) const;
};

#endif
