#ifndef TOP_K_HEAP_H
#define TOP_K_HEAP_H

#include <string>
#include <utility>
#include <vector>

class TopKHeap {
private:
	// One heap item stores event type and its frequency.
	struct HeapNode {
		std::string eventType;
		int frequency;
	};

	// Raw dynamic array used as the heap storage.
	HeapNode* nodes;
	// Current number of nodes inside the heap.
	int heapSize;
	// Maximum number of nodes to keep (k in top-k).
	int heapCapacity;

    // lower frequency is lower priority so we return true for the event with the lowest prio
	bool isLowerPriority(const HeapNode& a, const HeapNode& b) const;
	// this is a helper function to swap two nodes in the heap array
	void swapNodes(int i, int j);
	// another helper function 
	void heapifyUp(int index);
	// other helper function
	void heapifyDown(int index);

public:
	explicit TopKHeap(int k); // constructor to init the heap
	// Frees dynamic heap storage.
	~TopKHeap(); // destructor to free the memory used by the heap

	TopKHeap(const TopKHeap&) = delete;
	TopKHeap& operator=(const TopKHeap&) = delete;

	// Inserts an event type frequency into top-k structure.
	bool push(const std::string& eventType, int frequency);
	// Number of entries currently kept in heap.
	int size() const;
	// Maximum number of entries this heap keeps.
	int capacity() const;

	// Returns heap entries sorted from highest to lowest frequency.
	std::vector<std::pair<std::string, int>> getTopK() const;
};

#endif
