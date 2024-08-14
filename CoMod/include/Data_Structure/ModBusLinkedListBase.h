#pragma once
#include <Core/pch.h>
#include <Data_Structure/ModBusNode.h>

template <typename T>
class ModBus_LinkedList_Base
{
public:
	virtual ~ModBus_LinkedList_Base() = default;

	virtual void display(ModBus_Node<T>* _startNode, const std::bitset<2>& _showStatus, int check) = 0;
	virtual void push_back(const T& _data) = 0;											// Add node at the end of list
	virtual void push_front(const T& _data) = 0;										// Add node at the begin of list
	virtual void insertAt(const int& _index, const T& _data) = 0;						// Add node at specific index
	virtual void sortByValue(int l, int r, bool _reverse = false) = 0;					// Sort linked list only by node's value (Merge sort)
	virtual void sortByLink(ModBus_Node<T>** _headNode, bool _reverse = false) = 0;			// Sort linked list by actual node (Merge sort)
	virtual void setDataAt(const int& _index, const T& _data) = 0;						// Set data of node at specific index
	virtual void reverseByValue() = 0;													// Reverse linked list by each node's value
	virtual void reverseByLink() = 0;													// Reverse linked list by each node's link
	virtual bool getNodeAt(const int& _index, ModBus_Node<T>*& _node) = 0;						// Get node at specific index
	virtual bool isEmpty() = 0;															// Check if linked list is empty
	virtual bool isSorted(bool _reverse = false) = 0;									// Check if linked list is sorted
	virtual bool find(const T& _data, int& _index) = 0;									// Find specific index of specific data in list
	virtual ModBus_LinkedList_Base<T>* removeDuplicate() = 0;										// Remove duplicate elements in linked list
	virtual ModBus_Node<T>** nodeBegin() = 0;													// Return the first node in list
	virtual ModBus_Node<T>** nodeEnd() = 0;														// Return the last node in list
	virtual T pop_back() = 0;															// Remove last node in linked list
	virtual T pop_front() = 0;															// Remove first node in listed list
	virtual T removeAt(const int& _index) = 0;											// Remove node at specific index
	virtual T& operator[](const int& _index) = 0;
	virtual int getSize() = 0;

protected:
	virtual void mergeByValue(ModBus_LinkedList_Base<T>* _list, int l, int m, int r, bool _reverse = false) = 0;
	virtual void mergeByLink(ModBus_Node<T>** _headNode, ModBus_Node<T>* _leftArr, ModBus_Node<T>* _rightArr, bool _reverse = false) = 0;
	virtual void split(ModBus_Node<T>* _headNode, ModBus_Node<T>** leftArr, ModBus_Node<T>** rightArr) = 0;								// Seperate input list to 2 halves
};