#include "BinaryTree150.h"
#include<iostream>
#include<iomanip>
using namespace std;

BinaryTree150::BinaryTree150()
{
	root = nullptr;
}
BinaryTree150::BinaryTree150(const BinaryTree150& sourceTree)
{
	root = nullptr;
	copyTree(sourceTree.root);
}
BinaryTree150& BinaryTree150::operator = (const BinaryTree150& sourceTree)
{
	if (this == &sourceTree)
		return *this;
	deleteTree();
	root = nullptr;
	copyTree(sourceTree.root);
	return *this;
}
void BinaryTree150::copyTree(const nodePtr& otherTreeRoot)
{
	if (otherTreeRoot == nullptr)
		return;
	recursiveInsert(root, otherTreeRoot->item);
	copyTree(otherTreeRoot->left);
	copyTree(otherTreeRoot->right);
}

BinaryTree150::~BinaryTree150()
{
	recursiveDelete(root);
}
void BinaryTree150::deleteTree()
{
	recursiveDelete(root);
	root = nullptr;
}
void BinaryTree150::recursiveDelete(nodePtr& currentRoot)
{
	if (currentRoot == nullptr)
		return;
	recursiveDelete(currentRoot->left);
	recursiveDelete(currentRoot->right);
	delete currentRoot;
}

bool BinaryTree150::remove(BinaryTree150ElementType e)
{
	return recursiveRemove(e, root);
}
bool BinaryTree150::recursiveRemove(BinaryTree150ElementType e, nodePtr& currentRoot)
{
	if (currentRoot == nullptr)
		return false;
	if (e < currentRoot->item)
		return recursiveRemove(e, currentRoot->left);
	if (e > currentRoot->item)
		return recursiveRemove(e, currentRoot->right);
	if (currentRoot->left == nullptr)
	{
		nodePtr temp = currentRoot;
		currentRoot = currentRoot->right;
		delete temp;
		return true;
	}
	if (currentRoot->right == nullptr)
	{
		nodePtr temp = currentRoot;
		currentRoot = currentRoot->left;
		delete temp;
		return true;
	}
	nodePtr temp = findInOrderSuccessor(currentRoot->right);
	currentRoot->item = temp->item;
	return recursiveRemove(temp->item, temp); // currentRoot->right);
}

BinaryTree150::nodePtr BinaryTree150::findInOrderSuccessor(nodePtr& currentRoot)
{
	while (currentRoot->left != nullptr)
		currentRoot = currentRoot->left;
	return currentRoot;
}

void BinaryTree150::insert(BinaryTree150ElementType e)
{
	recursiveInsert(root, e);
}
void BinaryTree150::recursiveInsert(nodePtr& currentRoot, BinaryTree150ElementType e)
{
	if (currentRoot == nullptr)
	{
		currentRoot = makeNode(e);
		return;
	}
	if (e < currentRoot->item) // need to go left
		recursiveInsert(currentRoot->left, e);
	else // need to go right. NOTE: equal values go to the right.
		recursiveInsert(currentRoot->right, e);
}

void BinaryTree150::printInOrder(ostream& outputStream)
{
	recursivePrintInOrder(outputStream, root);
}
void BinaryTree150::recursivePrintInOrder(ostream& outputStream, nodePtr currentRoot)
{
	if (currentRoot == nullptr)
		return;
	recursivePrintInOrder(outputStream, currentRoot->left);
	outputStream << currentRoot->item << endl;
	recursivePrintInOrder(outputStream, currentRoot->right);
}

void BinaryTree150::printPreOrder(ostream& outputStream)
{
	recursivePrintPreOrder(outputStream, root);
}
void BinaryTree150::recursivePrintPreOrder(ostream& outputStream, nodePtr currentRoot)
{
	if (currentRoot == nullptr)
		return;
	outputStream << currentRoot->item << endl;
	recursivePrintPreOrder(outputStream, currentRoot->left);
	recursivePrintPreOrder(outputStream, currentRoot->right);
}

void BinaryTree150::printPostOrder(ostream& outputStream)
{
	recursivePrintPostOrder(outputStream, root);
}
void BinaryTree150::recursivePrintPostOrder(ostream& outputStream, nodePtr currentRoot)
{
	if (currentRoot == nullptr)
		return;
	recursivePrintPostOrder(outputStream, currentRoot->left);
	recursivePrintPostOrder(outputStream, currentRoot->right);
	outputStream << currentRoot->item << endl;
}

void BinaryTree150::printAsTree(ostream& outputStream)
{
	printAsTree(outputStream, root, 4, false, false);
}
// uses reverse-in-order traversal (reverse order)
void BinaryTree150::printAsTree(ostream& outputStream, nodePtr currentRoot, int tab_spaces, bool leftChild, bool rightChild)
{
	const int SPACE_SIZE = 5;
	if (currentRoot == nullptr)
		return;
	// go right:
	printAsTree(outputStream, currentRoot->right, tab_spaces + SPACE_SIZE, false, doIHaveTwoChildren(currentRoot));
	//outputStream << endl; // pad with a space first
	outputStream << setw(tab_spaces)
				<< ((currentRoot == root) ? '+' : printSiblingMarker(leftChild, rightChild))
				<< currentRoot->item << printChildrenMarker(currentRoot) << endl;
	printAsTree(outputStream, currentRoot->left, tab_spaces + SPACE_SIZE, doIHaveTwoChildren(currentRoot), false);
}
bool BinaryTree150::doIHaveTwoChildren(nodePtr currentRoot)
{
	return ((currentRoot->left != nullptr) && (currentRoot->right != nullptr));
}
char BinaryTree150::printSiblingMarker(bool left, bool right)
{
	if (left)
		return char(30); // char(30) is a down-pointing triangle, char(193) is a down-pointing T
	if (right)
		return char(31); // char(31) is an up-pointing triangle, char(194) is an up-pointing T
	return ' ';
}
char BinaryTree150::printChildrenMarker(nodePtr currentRoot)
{
	if ((currentRoot->left != nullptr) && (currentRoot->right != nullptr))
		return '<';
	if (currentRoot->left != nullptr)
		return '\\';
	if (currentRoot->right != nullptr)
		return '/';
	return ':';
}

BinaryTree150::nodePtr BinaryTree150::makeNode(BinaryTree150ElementType e)
{
	nodePtr temp = new node;
	temp->item = e;
	temp->left = temp->right = nullptr;
	return temp;
}

int BinaryTree150::size()
{
	return recursiveNodeCounter(root);
}
int BinaryTree150::recursiveNodeCounter(const nodePtr& currentRoot)
{
	if (currentRoot == nullptr)
		return 0;
	return 1 + recursiveNodeCounter(currentRoot->left) + recursiveNodeCounter(currentRoot->right);
}

bool BinaryTree150::contains(BinaryTree150ElementType e)
{
	return recursiveContains(root, e);
}
bool BinaryTree150::recursiveContains(const nodePtr& currentRoot, BinaryTree150ElementType e)
{
	if (currentRoot == nullptr)
		return false;
	if (currentRoot->item == e)
		return true;
	return recursiveContains(currentRoot->left, e) || recursiveContains(currentRoot->right, e);
}


ArrayBasedList BinaryTree150::trimTwigs() {
    return trimTwigsHelper(root, true);
}

bool BinaryTree150::isLeaf(nodePtr node) {
    return node != nullptr && node->left == nullptr && node->right == nullptr;
}

ArrayBasedList BinaryTree150::trimTwigsHelper(nodePtr& node, bool isRoot) {
    ArrayBasedList collectedTwigs;
    if (node == nullptr) return collectedTwigs;
    if (isLeaf(node)) return collectedTwigs;

    ArrayBasedList leftTwigs = trimTwigsHelper(node->left, false);
    ArrayBasedList rightTwigs = trimTwigsHelper(node->right, false);

    for (int i = 0; i < leftTwigs.getListSize(); ++i) {
        collectedTwigs.addToEnd(leftTwigs[i]);
    }
    for (int i = 0; i < rightTwigs.getListSize(); ++i) {
        collectedTwigs.addToEnd(rightTwigs[i]);
    }

    bool hasOnlyLeft = (node->left != nullptr && node->right == nullptr);
    bool hasOnlyRight = (node->right != nullptr && node->left == nullptr);

    if (!isRoot && (hasOnlyLeft || hasOnlyRight)) {
        nodePtr current = node;
        LinkedListWithTail twig;
        twig.addAtTail(current->item);

        while ((current->left && !current->right) || (!current->left && current->right)) {
            current = current->left ? current->left : current->right;
            twig.addAtTail(current->item);
        }

        if (isLeaf(current)) {
            cout << "Twig found starting at " << node->item << endl;
            collectedTwigs.addToEnd(twig);
            if (hasOnlyLeft) node->left = nullptr;
            if (hasOnlyRight) node->right = nullptr;
        }
    }
    return collectedTwigs;
}


