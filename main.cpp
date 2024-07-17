#include<Core/ModBusMain.h>
#include<Data_Structure/ModBusSingleLinkedList.h>
#include<Data_Structure/ModBusDoublyLinkedList.h>

int main(int argc, char *argv[])
{
	/* Test commit with detail */
	int a[6] = { 1, 4, 5, 3, 5, 2 };
	ModBus_Single_LinkedList<int> singlyLikedList(a, a + 6);

	std::cout << "\n\nDisplay origin list\n\n";
	singlyLikedList.display(singlyLikedList.nodeBegin(), std::bitset<2>("01"));
	ModBus_Node<int>* fistNode = singlyLikedList.nodeBegin();

	singlyLikedList.sortByLink(&fistNode);

	std::cout << "\n\nDisplay sorted list\n\n";
	singlyLikedList.display(singlyLikedList.nodeBegin(), std::bitset<2>("01"));


	return Main::runModBusMain(argc, argv);
}
