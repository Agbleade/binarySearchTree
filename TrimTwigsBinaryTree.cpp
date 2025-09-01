#include<iostream>
#include<iostream>
#include<ctime>
#include "ArrayBasedList.h"
#include "BinaryTree150.h"
#include "LinkedListWithTail.h"
using namespace std;

const int RANDOM_NUMBER_CEILING = 1000;
const int NUMBER_OF_NODES = 15;

void loadTree(BinaryTree150& tree, int numberOfNodes, int randomCeiling);

int main()
{
	BinaryTree150 tree;
	ArrayBasedList removedTwigs;
	srand(unsigned(time(NULL)));
	do
	{
		int numberNodes;
		cout << "How many nodes? (Less than 1 will quit the program): ";
		cin >> numberNodes;
		if (numberNodes < 1)
			break;
		loadTree(tree, numberNodes, RANDOM_NUMBER_CEILING);
		cout << "Starting Tree:\n";
		tree.printAsTree(cout);
		cout << "Finding and Removing Twigs:\n";
		removedTwigs = tree.trimTwigs();
		cout << "Twigs Removed:\n";
		removedTwigs.printList();
		cout << "Tree After Pruning Twigs:\n";
		tree.printAsTree(cout);
	} while (1);
	return 0;
}

void loadTree(BinaryTree150& tree, int numberOfNodes, int randomCeiling)
{
	int nextNumber;
	for (int i = 0; i < numberOfNodes; i++)
	{
		do
		{
			nextNumber = rand() % randomCeiling;
		} while (tree.contains(nextNumber));
		tree.insert(nextNumber);
	}
	for (int i = 0; i < 5; i++)
	{
		tree.insert(i);
	}
}