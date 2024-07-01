#pragma once
#include <Data_Structure/ModBusNode.h>

template <typename T>
ModBus_Node<T>::ModBus_Node()
{
	m_next = NULL;
	m_prev = NULL;
	m_data = T();
}

template <typename T>
ModBus_Node<T>::ModBus_Node(T _data)
{
	m_next = NULL;
	m_prev = NULL;
	m_data = _data;
}

template <typename T>
ModBus_Node<T>::~ModBus_Node()
{
	std::cout << "Delete node: " << this << " - " << this->m_data << std::endl;
	if (m_next)
	{
		delete m_next;
		m_next = NULL;
	}
	if (m_prev)
	{
		delete m_prev;
		m_prev = NULL;
	}
}