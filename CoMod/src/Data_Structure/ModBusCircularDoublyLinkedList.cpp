#pragma once
#include <Core/pch.h>
#include <Data_Structure/ModBusCircularDoublyLinkedList.h>

template <typename T>
ModBus_Circular_Doubly_LinkedList<T>::ModBus_Circular_Doubly_LinkedList()
{
	m_first = NULL;
	m_size = 0;
	m_isUnique = true;
}

template <typename T>
ModBus_Circular_Doubly_LinkedList<T>::ModBus_Circular_Doubly_LinkedList(T* _begin, T* _end)
{
	if (_begin == _end) {
		return; 
	}

	m_isUnique = false;
	m_size = 0;
	m_first = new ModBus_Node<T>(*_begin);
	m_first->m_next = m_first;
	m_first->m_prev = m_first;
	ModBus_Node<T>* pTemp = m_first;
	m_size++;
	_begin++;

	while (_begin < _end)
	{
		ModBus_Node<T>* pNewNode = new ModBus_Node<T>(*_begin);
		pNewNode->m_next = m_first;
		pNewNode->m_prev = pTemp;
		pTemp->m_next  = pNewNode;
		m_first->m_prev = pNewNode;
		pTemp = pNewNode;
		_begin++;
		m_size++;
	}
	/*m_temp->m_next = m_first;
	m_first->m_prev = m_temp;*/
	/*p->m_next = m_first;
	m_first->m_prev = p;*/
}

template <typename T>
ModBus_Circular_Doubly_LinkedList<T>::ModBus_Circular_Doubly_LinkedList(ModBus_Circular_Doubly_LinkedList<T>& _list)
{
	if (this == &_list)
	{
		throw(std::runtime_error("Self-assign. Terminate process!"));
	}
	m_size = _list.m_size;
	m_isUnique = _list.m_isUnique;
	m_first = new ModBus_Node<T>(_list.m_first->m_data);
	ModBus_Node<T>* p = m_first;
	ModBus_Node<T>* pTemp = _list.m_first->m_next;

	while (pTemp != m_first)
	{
		p->m_next = new ModBus_Node<T>(*pTemp);
		pTemp->m_prev = p;
		p = p->m_next;
		pTemp = pTemp->m_next;
	}
	p->m_next = m_first;
	m_first->m_prev = p;
}

template <typename T>
ModBus_Circular_Doubly_LinkedList<T>::~ModBus_Circular_Doubly_LinkedList()
{
	std::cout << "\n\nCleanning Single Linked List....\n\n";

	// Break the circle before free all nodes in circular linkedList
	ModBus_Node<T>* pLastNode = *(this->nodeEnd());
	pLastNode->m_next = nullptr;
	MOD_FREE_MEMORY(m_first)
}

/*
* This method display nodes in ModBus_Circular_Doubly_LinkedList with bitset:
* 
*   - first bit: reverse status (0: false, 1: true)
*   - second bit: fullShow status (0: false, 1: true)
*/
template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::display(ModBus_Node<T>* _startNode, const std::bitset<2>& _showStatus)
{
	// static bool bIsPassFirstNode = false;
	static int check = 0;
	switch ((int)_showStatus.to_ulong())
	{
	case 0:
		if (_startNode == m_first && check == 0)
		{
			// bIsPassFirstNode = true;
			check = 1;
			std::cout << _startNode->m_data << std::endl;
			display(_startNode->m_next, _showStatus);
		}
		if (_startNode != m_first)
		{
			std::cout << _startNode->m_data << std::endl;
			display(_startNode->m_next, _showStatus);
		}
		break;
	case 1:
		if (_startNode == m_first && check == 0)
		{
			check = 1;
			std::cout << "Node address: " << _startNode << " - Node data: " << _startNode->m_data << std::endl;
			display(_startNode->m_next, _showStatus);
		}
		if (_startNode != m_first)
		{
			std::cout << "Node address: " << _startNode << " - Node data: " << _startNode->m_data << std::endl;
			display(_startNode->m_next, _showStatus);
		}
		break;
	case 2:
		if (_startNode == m_first && check == 0)
		{
			check = 1;
			display(_startNode->m_next, _showStatus);
			std::cout << _startNode->m_data << std::endl;
		}
		if (_startNode != m_first)
		{
			display(_startNode->m_next, _showStatus);
			std::cout << _startNode->m_data << std::endl;
		}
		break;
	case 3:
		if (_startNode != m_first && check == 0)
		{
			check = 1;
			display(_startNode->m_next, _showStatus);
			std::cout << "Node address: " << _startNode << " - Node data: " << _startNode->m_data << std::endl;
		}
		if (_startNode != m_first)
		{
			display(_startNode->m_next, _showStatus);
			std::cout << "Node address: " << _startNode << " - Node data: " << _startNode->m_data << std::endl;
		}
		break;
	default:
		break;
	}

	// Reset check flag
	//bIsPassFirstNode = false;
	check = 0;
}

template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::push_back(const T& _data)
{
	ModBus_Node<T>* p = m_first;
	while (p->m_next != m_first)
	{
		p = p->m_next;
	}
	ModBus_Node<T>* newNode = new ModBus_Node<T>(_data);
	p->m_next = newNode;
	newNode->m_prev = p;
	newNode->m_next = m_first;
	m_first->m_prev = newNode;
	m_size++;
}

template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::push_front(const T& _data)
{
	ModBus_Node<T>* p = m_first;
	while (p->m_next != m_first)
	{
		p = p->m_next;
	}
	ModBus_Node<T>* newNode = new ModBus_Node<T>(_data);
	p->m_next = newNode;
	newNode->m_next = m_first;
	newNode->m_prev = p;
	m_first->m_prev = newNode;
	m_first = newNode;
	m_size++;
}

template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::insertAt(const int& _index, const T& _data)
{
	ModBus_Node<T>* p = m_first;

	for (int i = 0; i < _index - 1; i++)
	{
		p = p->m_next;
	}

	ModBus_Node<T>* newNode = new ModBus_Node<T>(_data);
	newNode->m_next = p->m_next;
	if (p->m_next != m_first) {
		p->m_next->m_prev = newNode;
	}
	p->m_next = newNode;
	newNode->m_prev = p;
	m_size++;
}

template <typename T>
T ModBus_Circular_Doubly_LinkedList<T>::pop_back()
{
	ModBus_Node<T>* p = m_first;
	ModBus_Node<T>* pTemp = NULL;

	while (p->m_next != m_first)
	{
		pTemp = p;
		p = p->m_next;
	}

	pTemp->m_next = m_first;
	m_first->m_prev = pTemp;
	T data = p->m_data;
	delete p;
	m_size--;
	return data;
}

template <typename T>
T ModBus_Circular_Doubly_LinkedList<T>::pop_front()
{
	ModBus_Node<T>* p = m_first;
	ModBus_Node<T>* pTemp = m_first;
	while (pTemp->m_next != m_first)
	{
		pTemp = pTemp->m_next;
	}
	m_first = m_first->m_next;
	pTemp->m_next = m_first;
	m_first->m_prev = pTemp;
	p->m_next = NULL;
	p->m_prev = NULL;
	T data = p->m_data;
	delete p;
	m_size--;
	return data;
}

template <typename T>
T ModBus_Circular_Doubly_LinkedList<T>::removeAt(const int& _index)
{
	ModBus_Node<T>* p = m_first;
	ModBus_Node<T>* pTemp = NULL;

	if (_index == 0) {
		// delete first node
		if (m_size == 1) {
			// If the list has only one node
			T data = m_first->m_data;
			MOD_FREE_MEMORY(m_first);
			m_first = nullptr;
			m_size--;
			return data;
		}
		else {
			// If the list has many nodes
			pTemp = m_first->m_prev;    // Save the last node
			m_first = m_first->m_next;  // Update the first node
			pTemp->m_next = m_first;    // The last node points to the new first node
			m_first->m_prev = pTemp;    // The first node points to the last node
		}
	}
	else
	{
		for (int i = 0; i < _index; i++)
		{
			pTemp = p;
			p = p->m_next;
		}
	}
	
	//  Update the linklist to remove node `p`
	if (p == m_first)
	{
		m_first = p->m_next;
	}

	pTemp->m_next = p->m_next; //The node before `p` points to the next node of `p`
	p->m_next->m_prev = pTemp; //// The next node of `p` points to the previous node `p`

	p->m_next = NULL;
	p->m_prev = NULL;

	T data = p->m_data;
	MOD_FREE_MEMORY(p);

	if (m_size > 0)
	{
		m_size--;
	}
	
	return data;
}

template <typename T>
int ModBus_Circular_Doubly_LinkedList<T>::getSize()
{
	return m_size;
}

template <typename T>
ModBus_Node<T>** ModBus_Circular_Doubly_LinkedList<T>::nodeBegin()
{
	return &this->m_first;
}

template <typename T>
ModBus_Node<T>** ModBus_Circular_Doubly_LinkedList<T>::nodeEnd()
{
	ModBus_Node<T>* p = m_first;
	while (p->m_next != m_first)
	{
		p = p->m_next;
	}
	return &p;
}

template <typename T>
bool ModBus_Circular_Doubly_LinkedList<T>::getNodeAt(const int& _index, ModBus_Node<T>*& _node)
{
	ModBus_Node<T>* p = m_first;
	for (int i = 0; i < _index; i++)
	{
		if (!p)
		{
			return false;
		}
		p = p->m_next;
	}
	_node = p;
	return true;
}

template<typename T>
bool ModBus_Circular_Doubly_LinkedList<T>::isEmpty()
{
	if (!m_first)
	{
		return false;
	}
	return true;
}

template<typename T>
bool ModBus_Circular_Doubly_LinkedList<T>::isSorted(bool _reverse)
{
	if (m_first == NULL)
		return true;

	for (ModBus_Node<T>* p = m_first; p->m_next != m_first; p = p->m_next)
	{
		if (p->m_data <= p->m_next->m_data)
		{
			return false;
		}
	}
	return true;
}

template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::setDataAt(const int& _index, const T& _data)
{
	ModBus_Node<T>* p = m_first;
	for (int i = 0; i < _index; i++)
	{
		p = p->m_next;
	}
	p->m_data = _data;
}

template <typename T>
bool ModBus_Circular_Doubly_LinkedList<T>::find(const T& _data, int& _index)
{
	ModBus_Node<T>* p = m_first;
	int countIndex = 0;

	do
	{
		if (p->m_data == _data)
		{
			_index = countIndex;
			return true;
		}
		p = p->m_next;
		countIndex++;
	} while (p != m_first);
	return false;
}

template<typename T>
ModBus_LinkedList_Base<T>* ModBus_Circular_Doubly_LinkedList<T>::removeDuplicate()
{
	ModBus_Node<T>* p = m_first;
	ModBus_Node<T>* pTemp = m_first;
	// Traverse list till the last node
	do
	{
		// Compare values of both pointers
		if (p->m_data != pTemp->m_data)
		{
			pTemp->m_next = p;
			pTemp = p;
		}
		// Set the temp to the next node
		p = p->m_next;
	} while (p != m_first);

	if (pTemp != p)
	{
		pTemp->m_next = m_first;
		m_first->m_prev = pTemp;
	}
	return this;
}

template <typename T>
T& ModBus_Circular_Doubly_LinkedList<T>::operator[](const int& _index)
{
	ModBus_Node<T>* p;
	this->getNodeAt(_index, p);
	return p->m_data;
}

template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::mergeByValue(ModBus_LinkedList_Base<T>* _list, int l, int m, int r, bool _reverse)
{
	int leftArrSize = m - l + 1;
	int rightArrSize = r - m;

	// Make left array
	T* left_arr = new T[leftArrSize];
	int leftArrCount = 0;
	for (int i = l; i <= m; i++)
	{
		*(left_arr + leftArrCount) = (*_list)[i];
		leftArrCount++;
	}

	// Make right array
	T* right_arr = new T[rightArrSize];
	int rightArrCount = 0;
	for (int i = m + 1; i <= r; i++)
	{
		*(right_arr + rightArrCount) = (*_list)[i];
		rightArrCount++;
	}

	leftArrCount = rightArrCount = 0;

	while (true)
	{
		if (leftArrCount == leftArrSize || rightArrCount == rightArrSize)
		{
			break;
		}

		if (*(left_arr + leftArrCount) <= *(right_arr + rightArrCount))
		{
			if (!_reverse)
			{
				(*_list)[l] = *(left_arr + leftArrCount);
				leftArrCount++;
			}
			else
			{
				(*_list)[l] = *(right_arr + rightArrCount);
				rightArrCount++;
			}
			l++;
		}
		else
		{
			if (!_reverse)
			{
				(*_list)[l] = *(right_arr + rightArrCount);
				rightArrCount++;
			}
			else
			{
				(*_list)[l] = *(left_arr + leftArrCount);
				leftArrCount++;
			}
			l++;
		}
	}
	while (leftArrCount < leftArrSize)
	{
		(*_list)[l] = *(left_arr + leftArrCount);
		leftArrCount++;
		l++;
	}
	while (rightArrCount < rightArrSize)
	{
		(*_list)[l] = *(right_arr + rightArrCount);
		rightArrCount++;
		l++;
	}

	delete[] left_arr;
	delete[] right_arr;
}

template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::sortByValue(int l, int r, bool _reverse)
{
	if (l >= r)
	{
		return;
	}
	int m = (l + r) / 2;
	sortByValue(l, m, _reverse);
	sortByValue(m + 1, r, _reverse);
	mergeByValue(this, l, m, r, _reverse);
}

template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::mergeByLink(ModBus_Node<T>** _headNode, ModBus_Node<T>* _leftArr, ModBus_Node<T>* _rightArr, bool _reverse)
{
	// Merging process
	ModBus_Node<T>* dummy = new ModBus_Node<T>();
	ModBus_Node<T>* currentNode = dummy;
	bool bLeftRemaining = false;

	// Mark head node of left part and right part
	ModBus_Node<T>* pLeftPivot = _leftArr;
	ModBus_Node<T>* pRightPivot = _rightArr;
	bool bLeftMove = false;
	bool bRightMove = false;

	while (true)
	{
		if (_leftArr->m_data <= _rightArr->m_data)
		{
			if (!_reverse)
			{
				currentNode->m_next = _leftArr;
				_leftArr->m_prev = currentNode;
				_leftArr = _leftArr->m_next;
				bLeftMove = true;
			}
			else
			{
				currentNode->m_next = _rightArr;
				_rightArr->m_prev = currentNode;
				_rightArr = _rightArr->m_next;
				bRightMove = true;
			}
			currentNode = currentNode->m_next;
		}
		else
		{
			if (!_reverse)
			{
				currentNode->m_next = _rightArr;
				_rightArr->m_prev = currentNode;
				_rightArr = _rightArr->m_next;
				bRightMove = true;
			}
			else
			{
				currentNode->m_next = _leftArr;
				_leftArr->m_prev = currentNode;
				_leftArr = _leftArr->m_next;
				bLeftMove = true;
			}
			currentNode = currentNode->m_next;
		}

		// Check if one of 2 array finished compare last node
		if (_rightArr == pRightPivot)
		{
			if (bRightMove)
			{
				bLeftRemaining = true;
				break;
			}
		}

		if (_leftArr == pLeftPivot)
		{
			if (bLeftMove)
			{
				bLeftRemaining = false;
				break;
			}
		}
	}

	// Update head node.
	*_headNode = dummy->m_next;

	// For each list merged, point last node to head node.
	ModBus_Node<T>* pivot = bLeftRemaining ? pLeftPivot : pRightPivot;
	
	
	if (bLeftRemaining)
	{
		currentNode->m_next = _leftArr;
		_leftArr->m_prev = currentNode;
	}
	else
	{
		currentNode->m_next = _rightArr;
		_rightArr->m_prev = currentNode;
	}

	if (currentNode->m_next)
	{
		currentNode = currentNode->m_next;
		while (currentNode->m_next != pivot)
		{
			currentNode = currentNode->m_next;
		}
		currentNode->m_next = *_headNode;
		(*_headNode)->m_prev = currentNode;
	}

	dummy->m_next = NULL;
	MOD_FREE_MEMORY(dummy);
	
}

template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::split(ModBus_Node<T>* _headNode, ModBus_Node<T>** _leftArr, ModBus_Node<T>** _rightArr)
{
	// In case list is empty or sub-list just have one element
	if (!_headNode || !_headNode->m_next)
	{
		*_leftArr = _headNode;
		*_rightArr = NULL;
		return;
	}

	ModBus_Node<T>* pTemp = _headNode;
	ModBus_Node<T>* p = _headNode->m_next;

	while (p != _headNode)
	{
		p = p->m_next;
		if (p != _headNode)
		{
			pTemp = pTemp->m_next;
			p = p->m_next;
		}
	}
	*_leftArr = _headNode;
	*_rightArr = pTemp->m_next;

	// Kepp 2  sub-lists still 'circular' after splited from parent list
	ModBus_Node<T>* iter = *_rightArr;
	while (iter->m_next != _headNode)
	{
		iter = iter->m_next;
	}
	iter->m_next = *_rightArr;
	(*_rightArr)->m_prev = iter;
	pTemp->m_next = _headNode;
	_headNode->m_prev = pTemp;
	
}

template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::sortByLink(ModBus_Node<T>** _headNode, bool _reverse)
{

	ModBus_Node<T>* head = *_headNode;
	ModBus_Node<T>* left, * right;

	if (head->m_next == head)
	{
		return;
	}

	this->split(head, &left, &right);

	sortByLink(&left, _reverse);
	sortByLink(&right, _reverse);
	mergeByLink(_headNode, left, right, _reverse);
}

template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::reverseByValue()
{
	ModBus_Node<T>* p = m_first;
	T* tmpArr = new T[m_size];

	do
	{
		*tmpArr = p->m_data;
		p = p->m_next;
		tmpArr++;
	} while (p != m_first);

	tmpArr--;
	p = m_first;

	do
	{
		p->m_data = *tmpArr;
		tmpArr--;
		p = p->m_next;
	} while (p != m_first);

	tmpArr++;
	delete[] tmpArr;
}

template <typename T>
void ModBus_Circular_Doubly_LinkedList<T>::reverseByLink()
{
	ModBus_Node<T>* p = m_first;
	ModBus_Node<T>* pTemp1, * pTemp2;
	pTemp2 = pTemp1 = NULL;

	do
	{
		pTemp2 = pTemp1;
		pTemp1 = p;
		p = p->m_next;
		pTemp1->m_next = pTemp2;
	} while (p != m_first);
	m_first = pTemp1;
}