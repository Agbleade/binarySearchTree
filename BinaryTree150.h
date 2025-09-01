// BinaryTree150.h
#pragma once
#include <iostream>
#include <iomanip>
#include "ArrayBasedList.h"
using namespace std;

class BinaryTree150
{
private:
    typedef int BinaryTree150ElementType;
    struct node;
    typedef node* nodePtr;
    struct node
    {
        BinaryTree150ElementType item;
        nodePtr left, right;
    };

    nodePtr root;

    nodePtr makeNode(BinaryTree150ElementType e);
    void recursivePrintInOrder(ostream& outputStream, nodePtr currentRoot);
    void recursiveInsert(nodePtr& currentRoot, BinaryTree150ElementType e);
    void recursivePrintPreOrder(ostream& outputStream, nodePtr currentRoot);
    void recursivePrintPostOrder(ostream& outputStream, nodePtr currentRoot);
    void recursiveDelete(nodePtr& currentRoot);
    void copyTree(const nodePtr& otherTreeRoot);
    int recursiveNodeCounter(const nodePtr& currentRoot);
    bool recursiveContains(const nodePtr& currentRoot, BinaryTree150ElementType e);
    bool recursiveRemove(BinaryTree150ElementType e, nodePtr& currentRoot);
    nodePtr findInOrderSuccessor(nodePtr& currentRoot);
    void printAsTree(ostream& outputStream, nodePtr currentRoot, int tab_spaces, bool leftChild, bool rightChild);
    bool doIHaveTwoChildren(nodePtr currentRoot);
    char printSiblingMarker(bool left, bool right);
    char printChildrenMarker(nodePtr currentRoot);

    ArrayBasedList trimTwigsHelper(nodePtr& node, bool isRoot);
    bool isLeaf(nodePtr node);

public:
    BinaryTree150();
    BinaryTree150(const BinaryTree150& sourceTree);
    BinaryTree150& operator = (const BinaryTree150& sourceTree);
    ~BinaryTree150();
    void deleteTree();
    bool remove(BinaryTree150ElementType e);
    int size();
    void insert(BinaryTree150ElementType e);
    void printInOrder(ostream& outputStream);
    void printPreOrder(ostream& outputStream);
    void printPostOrder(ostream& outputStream);
    void printAsTree(ostream& outputStream);
    bool contains(BinaryTree150ElementType e);

    ArrayBasedList trimTwigs();
};