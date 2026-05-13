#include <cassert>
#include <iostream>

#include "FrequencyMap.h"

int main() {
    FrequencyMap freq;

    // Initially empty
    assert(freq.getUniqueEventCount() == 0);
    assert(freq.getFrequency("LOGIN") == 0);

    // Add events
    freq.increment("LOGIN");
    freq.increment("LOGIN");
    freq.increment("PAYMENT");
    freq.increment("LOGOUT");
    freq.increment("LOGIN");
    freq.increment("PAYMENT");

    // Check counts
    assert(freq.getFrequency("LOGIN") == 3);
    assert(freq.getFrequency("PAYMENT") == 2);
    assert(freq.getFrequency("LOGOUT") == 1);

    // Unique count
    assert(freq.getUniqueEventCount() == 3);

    // Most frequent
    std::string most = freq.getMostFrequent();
    assert(most == "LOGIN");

    // Test getAll
    std::string keys[10];
    int values[10];
    int count = 0;

    freq.getAll(keys, values, count);

    assert(count == 3);

    bool foundLogin = false;
    bool foundPayment = false;
    bool foundLogout = false;

    for (int i = 0; i < count; i++) {
        if (keys[i] == "LOGIN" && values[i] == 3)
            foundLogin = true;
        if (keys[i] == "PAYMENT" && values[i] == 2)
            foundPayment = true;
        if (keys[i] == "LOGOUT" && values[i] == 1)
            foundLogout = true;
    }

    assert(foundLogin && foundPayment && foundLogout);

    std::cout << "FrequencyMap tests passed.\n";
    return 0;
}