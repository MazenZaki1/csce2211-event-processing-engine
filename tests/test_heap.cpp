#include <cassert>
#include <iostream>
#include <vector>

#include "TopKHeap.h"

int main() {
	TopKHeap heap(3);

	assert(heap.capacity() == 3);
	assert(heap.size() == 0);

	assert(heap.push("LOGOUT", 1));
	assert(heap.push("PAYMENT", 5));
	assert(heap.push("LOGIN", 3));

	assert(heap.size() == 3);

	// Should replace the current minimum in top-k.
	assert(heap.push("SEARCH", 4));
	// Should not affect top-k because frequency is too small.
	assert(heap.push("UNKNOWN", 0));

	std::vector<std::pair<std::string, int>> topK = heap.getTopK();

	assert(topK.size() == 3);
	assert(topK[0].first == "PAYMENT" && topK[0].second == 5);
	assert(topK[1].first == "SEARCH" && topK[1].second == 4);
	assert(topK[2].first == "LOGIN" && topK[2].second == 3);

	std::cout << "Standalone heap tests passed.\n";
	return 0;
}
