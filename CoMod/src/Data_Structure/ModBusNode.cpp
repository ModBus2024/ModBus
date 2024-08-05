#pragma once
#include <Data_Structure/ModBusNode.h>
#include <Core/pch.h>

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
	MOD_FREE_MEMORY(m_next);
	MOD_FREE_MEMORY(m_prev);
}