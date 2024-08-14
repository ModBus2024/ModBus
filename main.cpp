#include<Core/ModBusMain.h>
#include<Data_Structure/ModBusCircularSinglyLinkedList.h>
#include<Data_Structure/ModBusCircularDoublyLinkedList.h>

int main(int argc, char *argv[])
{
	// Test singly linked list with variable type is int
	std::cout << "\n\n-----------------------\n\n";
	std::cout << "\n\nTest Singly Linked List\n\n";
	int a[7] = { 1, 4, 5, 3, -5, 2, 4 };
	ModBus_Circular_Singly_LinkedList<int> singlyCircularLikedList(a, a + 7);

	std::cout << "\n\nDisplay origin list\n\n";
	singlyCircularLikedList.display(*singlyCircularLikedList.nodeBegin(), std::bitset<2>("01"), 0);
	ModBus_Node<int>** firstNodeSingly = singlyCircularLikedList.nodeBegin();

	std::cout << "\n\nDisplay sorted list by value\n\n";
	singlyCircularLikedList.sortByValue(0, singlyCircularLikedList.getSize() - 1);
	singlyCircularLikedList.display(*singlyCircularLikedList.nodeBegin(), std::bitset<2>("01"), 0);
	std::cout << "\n\n";

	std::cout << "\n\nDisplay list removed duplicate\n\n";
	singlyCircularLikedList.removeDuplicate();
	singlyCircularLikedList.display(*singlyCircularLikedList.nodeBegin(), std::bitset<2>("01"), 0);
	std::cout << "\n\n";

	singlyCircularLikedList.removeAt(2);
	singlyCircularLikedList.display(*singlyCircularLikedList.nodeBegin(), std::bitset<2>("01"), 0);
	std::cout << "\n\n";

	singlyCircularLikedList.push_front(0);
	singlyCircularLikedList.display(*singlyCircularLikedList.nodeBegin(), std::bitset<2>("01"), 0);
	std::cout << "\n\n";

	singlyCircularLikedList.insertAt(3, 3);
	singlyCircularLikedList.display(*singlyCircularLikedList.nodeBegin(), std::bitset<2>("01"), 0);
	std::cout << "\n\n";

	std::cout << "\n\nDisplay sorted list by link\n\n";
	singlyCircularLikedList.sortByLink(firstNodeSingly);
	singlyCircularLikedList.display(*singlyCircularLikedList.nodeBegin(), std::bitset<2>("01"), 0);
	std::cout << "\n\n";

	return Main::runModBusMain(argc, argv);
}
