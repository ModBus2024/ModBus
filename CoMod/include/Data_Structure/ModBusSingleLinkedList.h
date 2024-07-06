#pragma once
#include <Core/pch.h>
#include "ModBusLinkedListBase.h"
#include "ModBusNode.h"

template <typename T>
class ModBus_Single_LinkedList : public ModBus_LinkedList_Base
{
public:
	ModBus_Single_LinkedList();
	ModBus_Single_LinkedList(T* _begin, T* _end);
	ModBus_Single_LinkedList(ModBus_Single_LinkedList<T>& _list);
	~ModBus_Single_LinkedList();

	void display(ModBus_Node<T>* _startNode, const std::bitset<2>& _showStatus);
	void push_back(const T& _data);											// Add node at the end of list
	void push_front(const T& _data);										// Add node at the begin of list
	void insertAt(const int& _index, const T& _data);						// Add node at specific index
	void sortByValue(int l, int r, bool _reverse = false);					// Sort linked list only by node's value (Merge sort)
	void sortByLink(ModBus_Node<T>** _headNode, bool _reverse = false);			// Sort linked list by actual node (Merge sort)
	void setDataAt(const int& _index, const T& _data);						// Set data of node at specific index
	void revertByValue();													// Revert linked list by each node's value
	void revertByLink();													// Revert linked list by each node's link
	bool getNodeAt(const int& _index, ModBus_Node<T>*& _node);						// Get node at specific index
	bool isEmpty();															// Check if linked list is empty
	bool isSorted(bool _reverse = false);									// Check if linked list is sorted
	bool find(const T& _data, int& _index);									// Find specific index of specific data in list
	ModBus_Single_LinkedList<T>& removeDuplicate();							// Remove duplicate elements in linked list
	ModBus_Node<T>* nodeBegin();													// Return the first node in list
	ModBus_Node<T>* nodeEnd();														// Return the last node in list
	T pop_back();															// Remove last node in linked list
	T pop_front();															// Remove first node in listed list
	T removeAt(const int& _index);											// Remove node at specific index
	T& operator[](const int& _index);
	int getSize();

protected:
	void mergeByValue(ModBus_Single_LinkedList<T>& _list, int l, int m, int r, bool _reverse = false);
	void mergeByLink(ModBus_Node<T>** _headNode, ModBus_Node<T>* _leftArr, ModBus_Node<T>* _rightArr, bool _reverse = false);
	void split(ModBus_Node<T>* _headNode, ModBus_Node<T>** leftArr, ModBus_Node<T>** rightArr);								// Seperate input list to 2 halves

private:
	ModBus_Node<T>* m_first;
	int m_size;
	bool m_isUnique;	// Unique status of ModBus_Single_LinkedList
};