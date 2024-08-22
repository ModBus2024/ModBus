#include<Core/ModBusMain.h>
#include<Data_Structure/ModBusCircularSinglyLinkedList.h>
#include<Data_Structure/ModBusCircularDoublyLinkedList.h>

int main(int argc, char *argv[])
{
	// Test singly linked list with variable type is int
	std::cout << "\n\n-----------------------\n\n";
	std::cout << "\n\nTest Singly Linked List\n\n";
	int a[7] = { 1, 4, 5, 3, -5, 2, 4 };
	ModBus_Circular_Singly_LinkedList<int> singlyLikedList(a, a + 7);

	std::cout << "\n\nDisplay origin list\n\n";
	singlyLikedList.display(*singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	ModBus_Node<int>** firstNodeSingly = singlyLikedList.nodeBegin();

	std::cout << "\n\nDisplay sorted list by value\n\n";
	singlyLikedList.sortByValue(0, singlyLikedList.getSize() - 1);
	singlyLikedList.display(*singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	std::cout << "\n\nDisplay list removed duplicate\n\n";
	singlyLikedList.removeDuplicate();
	singlyLikedList.display(*singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	singlyLikedList.removeAt(2);
	singlyLikedList.display(*singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	singlyLikedList.push_front(0);
	singlyLikedList.display(*singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	singlyLikedList.insertAt(3, 3);
	singlyLikedList.display(*singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	std::cout << "\n\nDisplay sorted list by link\n\n";
	singlyLikedList.sortByLink(firstNodeSingly);
	singlyLikedList.display(*singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	// Test doubly linked list with variable type is float
	std::cout << "\n\n-----------------------\n\n";
	std::cout << "\n\nTest Doubly Linked List\n\n";
	float b[7] = { 1.1, 4.4, -5.5, 3.3, -5.5, 2, 4 };
	ModBus_Circular_Doubly_LinkedList<float> doublyLikedList(b, b + 7);

	std::cout << "\n\nDisplay origin list\n\n";
	doublyLikedList.display(*doublyLikedList.nodeBegin(), std::bitset<2>("01"));
	ModBus_Node<float>** firstNodeDoubly = doublyLikedList.nodeBegin();

	std::cout << "\n\nDisplay sorted list by value\n\n";
	doublyLikedList.sortByValue(0, doublyLikedList.getSize() - 1);
	doublyLikedList.display(*doublyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	std::cout << "\n\nDisplay list removed duplicate\n\n";
	doublyLikedList.removeDuplicate();
	doublyLikedList.display(*doublyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	doublyLikedList.removeAt(2);
	doublyLikedList.display(*doublyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	doublyLikedList.push_front(0);
	doublyLikedList.display(*doublyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	doublyLikedList.insertAt(3, 3);
	doublyLikedList.display(*doublyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	std::cout << "\n\nDisplay sorted list by link\n\n";
	doublyLikedList.sortByLink(firstNodeDoubly);
	doublyLikedList.display(*doublyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	// Test doubly linked list with variable type is char
	std::cout << "\n\n-----------------------\n\n";
	std::cout << "\n\nTest Doubly Linked List\n\n";
	char c[7] = { 'a', 'c', 'e', 'd', 'b', 'g', 'b' };
	ModBus_Circular_Doubly_LinkedList<char> doublyLikedList1(c, c + 7);

	std::cout << "\n\nDisplay origin list\n\n";
	doublyLikedList1.display(*doublyLikedList1.nodeBegin(), std::bitset<2>("01"));
	ModBus_Node<char>** firstNodeDoubly1 = doublyLikedList1.nodeBegin();

	std::cout << "\n\nDisplay sorted list by value\n\n";
	doublyLikedList1.sortByValue(0, doublyLikedList1.getSize() - 1);
	doublyLikedList1.display(*doublyLikedList1.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	std::cout << "\n\nDisplay list removed duplicate\n\n";
	doublyLikedList1.removeDuplicate();
	doublyLikedList1.display(*doublyLikedList1.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	doublyLikedList1.removeAt(2);
	doublyLikedList1.display(*doublyLikedList1.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	doublyLikedList1.push_front('h');
	doublyLikedList1.display(*doublyLikedList1.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	doublyLikedList1.insertAt(3, 'b');
	doublyLikedList1.display(*doublyLikedList1.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	std::cout << "\n\nDisplay sorted list by link\n\n";
	doublyLikedList1.sortByLink(firstNodeDoubly1);
	doublyLikedList1.display(*doublyLikedList1.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	return Main::runModBusMain(argc, argv);
}
