#include<Core/ModBusMain.h>
#include<Data_Structure/ModBusSinglyLinkedList.h>
#include<Data_Structure/ModBusDoublyLinkedList.h>

int main(int argc, char *argv[])
{
	// Test singly linked list
	int a[6] = { 1, 4, 5, 3, -5, 2 };
	ModBus_Singly_LinkedList<int> singlyLikedList(a, a + 6);

	std::cout << "\n\nDisplay origin list\n\n";
	singlyLikedList.display(*singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	ModBus_Node<int>** fistNode = singlyLikedList.nodeBegin();

	singlyLikedList.sortByLink(fistNode);
	singlyLikedList.display(*singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	singlyLikedList.sortByValue(0, singlyLikedList.getSize() - 1);
	singlyLikedList.display(*singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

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

	std::cout << "\n\nDisplay sorted list\n\n";
	singlyLikedList.display(*singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	std::cout << "\n\n";

	//// Test doubly linked list
	//int a[6] = { 1, 4, 5, 3, -5, 2 };
	//ModBus_Doubly_LinkedList<int> doublyLikedList(a, a + 6);

	//std::cout << "\n\nDisplay origin list\n\n";
	//doublyLikedList.display(doublyLikedList.nodeBegin(), std::bitset<2>("01"));
	//ModBus_Node<int>* fistNode = doublyLikedList.nodeBegin();

	//doublyLikedList.sortByLink(&fistNode);
	////singlyLikedList.sortByValue(0, singlyLikedList.getSize() - 1);

	//doublyLikedList.removeDuplicate();
	//doublyLikedList.removeAt(2);
	//doublyLikedList.push_front(0);
	//doublyLikedList.insertAt(3, 3);

	//std::cout << "\n\nDisplay sorted list\n\n";
	//doublyLikedList.display(doublyLikedList.nodeBegin(), std::bitset<2>("01"));


	return Main::runModBusMain(argc, argv);
}
