#pragma once
#include <Core/pch.h>
#include <Data_Structure/ModBusLinkedListBase.h>

template <typename T>
class ModBus_Circular_Doubly_LinkedList : public ModBus_LinkedList_Base<T>
{
public:
	ModBus_Circular_Doubly_LinkedList();
	ModBus_Circular_Doubly_LinkedList(T* _begin, T* _end);
	ModBus_Circular_Doubly_LinkedList(ModBus_Circular_Doubly_LinkedList<T>& _list);
	~ModBus_Circular_Doubly_LinkedList();

	void display(ModBus_Node<T>* _startNode, const std::bitset<2>& _showStatus, int check = 0) override;
	void push_back(const T& _data) override;											// Add node at the end of list
	void push_front(const T& _data) override;										// Add node at the begin of list
	void insertAt(const int& _index, const T& _data) override;						// Add node at specific index
	void sortByValue(int l, int r, bool _reverse = false) override;					// Sort linked list only by node's value (Merge sort)
	void sortByLink(ModBus_Node<T>** _headNode, bool _reverse = false) override;			// Sort linked list by actual node (Merge sort)
	void setDataAt(const int& _index, const T& _data) override;						// Set data of node at specific index
	void reverseByValue() override;													// Reverse linked list by each node's value
	void reverseByLink() override;													// Reverse linked list by each node's link
	bool getNodeAt(const int& _index, ModBus_Node<T>*& _node) override;						// Get node at specific index
	bool isEmpty() override;															// Check if linked list is empty
	bool isSorted(bool _reverse = false) override;									// Check if linked list is sorted
	bool find(const T& _data, int& _index) override;									// Find specific index of specific data in list
	ModBus_LinkedList_Base<T>* removeDuplicate() override;							// Remove duplicate elements in linked list
	ModBus_Node<T>** nodeBegin() override;													// Return the first node in list
	ModBus_Node<T>** nodeEnd() override;														// Return the last node in list
	T pop_back() override;															// Remove last node in linked list
	T pop_front() override;															// Remove first node in listed list
	T removeAt(const int& _index) override;											// Remove node at specific index
	T& operator[](const int& _index) override;
	int getSize() override;

protected:
	void mergeByValue(ModBus_LinkedList_Base<T>* _list, int l, int m, int r, bool _reverse = false) override;
	void mergeByLink(ModBus_Node<T>** _headNode, ModBus_Node<T>* _leftArr, ModBus_Node<T>* _rightArr, bool _reverse = false) override;
	void split(ModBus_Node<T>* _headNode, ModBus_Node<T>** leftArr, ModBus_Node<T>** rightArr) override;								// Seperate input list to 2 halves

private:
	ModBus_Node<T>* m_first;
	int m_size;
	bool m_isUnique;	// Unique status of ModBus_Circular_Doubly_LinkedList
};

// explicit instantiations
template class ModBus_Circular_Doubly_LinkedList<char>;
template class ModBus_Circular_Doubly_LinkedList<unsigned char>;
template class ModBus_Circular_Doubly_LinkedList<signed char>;
template class ModBus_Circular_Doubly_LinkedList<int>;
template class ModBus_Circular_Doubly_LinkedList<unsigned int>;
template class ModBus_Circular_Doubly_LinkedList<short>;
template class ModBus_Circular_Doubly_LinkedList<unsigned short>;
template class ModBus_Circular_Doubly_LinkedList<long>;
template class ModBus_Circular_Doubly_LinkedList<unsigned long>;
template class ModBus_Circular_Doubly_LinkedList<float>;
template class ModBus_Circular_Doubly_LinkedList<double>;
template class ModBus_Circular_Doubly_LinkedList<long double>;