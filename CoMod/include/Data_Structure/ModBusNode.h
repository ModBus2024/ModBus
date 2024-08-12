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

// explicit instantiations
template class ModBus_Node<char>;
template class ModBus_Node<unsigned char>;
template class ModBus_Node<signed char>;
template class ModBus_Node<int>;
template class ModBus_Node<unsigned int>;
template class ModBus_Node<short>;
template class ModBus_Node<unsigned short>;
template class ModBus_Node<long>;
template class ModBus_Node<unsigned long>;
template class ModBus_Node<float>;
template class ModBus_Node<double>;
template class ModBus_Node<long double>;