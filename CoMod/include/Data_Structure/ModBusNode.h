#pragma once
#include <Core/pch.h>

template <typename T>

class ModBus_Node
{
public:
	ModBus_Node();
	ModBus_Node(T _data);
	~ModBus_Node();

	T m_data;
	ModBus_Node<T>* m_next;
	ModBus_Node<T>* m_prev;
};

template class ModBus_Node<int>;
template class ModBus_Node<float>;