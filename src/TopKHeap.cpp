#include "TopKHeap.h"

// Initializes a fixed-size min-heap for top-k tracking.
TopKHeap::TopKHeap(int k) : nodes(nullptr), heapSize(0), heapCapacity(k) {
	if (heapCapacity < 1) {
		heapCapacity = 1;
	}
	nodes = new HeapNode[heapCapacity];
}

// Releases heap storage.
TopKHeap::~TopKHeap() {
	delete[] nodes;
}

// Lower priority means smaller frequency. If tied, lexicographically larger type is lower priority.
bool TopKHeap::isLowerPriority(const HeapNode& a, const HeapNode& b) const {
	if (a.frequency != b.frequency) {
		return a.frequency < b.frequency;
	}
	return a.eventType > b.eventType;
}

// Swaps two positions in heap array.
void TopKHeap::swapNodes(int i, int j) {
	HeapNode temp = nodes[i];
	nodes[i] = nodes[j];
	nodes[j] = temp;
}

// Moves a node up until min-heap order is valid.
void TopKHeap::heapifyUp(int index) {
	while (index > 0) {
		int parent = (index - 1) / 2;
		if (!isLowerPriority(nodes[index], nodes[parent])) {
			break;
		}
		swapNodes(index, parent);
		index = parent;
	}
}

// Moves a node down until min-heap order is valid.
void TopKHeap::heapifyDown(int index) {
	while (true) {
		int left = (2 * index) + 1;
		int right = (2 * index) + 2;
		int smallest = index;

		if (left < heapSize && isLowerPriority(nodes[left], nodes[smallest])) {
			smallest = left;
		}
		if (right < heapSize && isLowerPriority(nodes[right], nodes[smallest])) {
			smallest = right;
		}

		if (smallest == index) {
			break;
		}

		swapNodes(index, smallest);
		index = smallest;
	}
}

// Adds an item to top-k set. If heap is full, only replaces root when new item has higher priority.
bool TopKHeap::push(const std::string& eventType, int frequency) {
	HeapNode newNode = {eventType, frequency}; // we start by 

	if (heapSize < heapCapacity) {
		nodes[heapSize] = newNode;
		heapifyUp(heapSize);
		heapSize++;
		return true;
	}

	bool shouldReplaceRoot = isLowerPriority(newNode, nodes[0]) == false;
	if (shouldReplaceRoot == false) {
		return true;
	}

	nodes[0] = newNode;
	heapifyDown(0);
	return true;
}

// Returns current number of kept entries.
int TopKHeap::size() const {
	return heapSize;
}

// Returns configured k.
int TopKHeap::capacity() const {
	return heapCapacity;
}

// Returns entries ordered by descending frequency for display.
std::vector<std::pair<std::string, int>> TopKHeap::getTopK() const {
	std::vector<std::pair<std::string, int>> result;
	result.reserve(heapSize);

	for (int i = 0; i < heapSize; i++) {
		result.push_back(std::make_pair(nodes[i].eventType, nodes[i].frequency));
	}

	// Sort descending by frequency for presentation.
	for (int i = 1; i < static_cast<int>(result.size()); i++) {
		std::pair<std::string, int> current = result[i];
		int j = i - 1;

		while (j >= 0) {
			bool shouldMove = false;
			if (result[j].second < current.second) {
				shouldMove = true;
			} else if (result[j].second == current.second && result[j].first > current.first) {
				shouldMove = true;
			}

			if (!shouldMove) {
				break;
			}

			result[j + 1] = result[j];
			j--;
		}

		result[j + 1] = current;
	}

	return result;
}
