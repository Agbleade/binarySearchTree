#include "LinkedListWithTail.h"
#include<iostream>
using namespace std;

LinkedListWithTail::LinkedListWithTail()
{
	head = tail = nullptr;
}

LinkedListWithTail::LinkedListWithTail(const LinkedListWithTail &sourceList)
{
	copyList(sourceList);
}

LinkedListWithTail& LinkedListWithTail::operator = (const LinkedListWithTail &sourceList)
{
	if (this == &sourceList) // checks for x = x;
		return *this;
	deleteList(); // erase the current list
	copyList(sourceList);
	return *this;
}

void LinkedListWithTail::copyList(const LinkedListWithTail &sourceList)
{
	if (sourceList.head == nullptr)
	{
		head = tail = nullptr;
		return;
	}
	head = new node;
	head->next = nullptr;
	head->item = sourceList.head->item;
	nodePtr sourceListPointer;
	sourceListPointer = sourceList.head->next; // points at the 2nd node in the source list.
	tail = head; // points at the 1st node in the new list (giving access to head->next)
	while (sourceListPointer != nullptr)
	{
		tail->next = new node; // creates a new node on the end of the new list.
		tail = tail->next; // moves to that new node at the end
		tail->next = nullptr; // sealing off the end in case this is the last node
		tail->item = sourceListPointer->item; // copying the current item into new list
		sourceListPointer = sourceListPointer->next; // advances to the next node in source list.
	}
}

LinkedListWithTail::~LinkedListWithTail()
{
	deleteList();
}

void LinkedListWithTail::deleteList()
{
	nodePtr temp;
	while (head != nullptr)
	{
		temp = head;
		head = head->next;
		delete temp;
	}
	tail = nullptr;
}

elementTypeLinkedListWithTail LinkedListWithTail::peek() const
{
	if (head == nullptr)
	{
		cerr << " list is empty ";
		exit(1);
	}
	return head->item;
}

elementTypeLinkedListWithTail LinkedListWithTail::peekAtTail() const
{
	if (tail == nullptr)
	{
		cerr << " list is empty ";
		exit(1);
	}
	return tail->item;
}

void LinkedListWithTail::addAtHead(elementTypeLinkedListWithTail e)
{
	nodePtr temp = new node;
	temp->item = e;
	temp->next = head;
	head = temp;
	if (tail == nullptr)
		tail = head;
}

void LinkedListWithTail::addAtTail(elementTypeLinkedListWithTail e)
{
	if (tail == nullptr)
		head = tail = new node;
	else
	{
		tail->next = new node; // adds node to end of list
		tail = tail->next; // move tail to new end node.
	}
	tail->next = nullptr; // sealing off the end of the list
	tail->item = e; // adding new element to the new node.
}

bool LinkedListWithTail::insertAt(int position, elementTypeLinkedListWithTail e) 
{
	if (position < 0)
		return false;
	if (position == 0) 
	{
		addAtHead(e);
		return true;
	}
	int currPosition = 0;
	nodePtr temp = head;
	while ((currPosition < (position - 1)) && (temp != nullptr))
	{
		currPosition++;
		temp = temp->next;
	}
	if (temp == nullptr) // position was too high
		return false;
	nodePtr newNode = new node;
	newNode->item = e; // add the new item to the node
	newNode->next = temp->next; // point the new node at its next node
	temp->next = newNode; // point the previous node to the new node
	if (tail == temp)
		tail = newNode;
	return true;
}

bool LinkedListWithTail::removeAtHead()
{
	if (head == nullptr)
		return false;
	nodePtr temp = head;
	head = head->next;
	delete temp;
	if (head == nullptr)
		tail = nullptr;
	return true;
}
bool LinkedListWithTail::removeAt(int position)
{
	if (position < 0)
		return false;
	if (position == 0)
	{
		return removeAtHead();
	}
	int currPosition = 0;
	nodePtr temp = head;
	while ((currPosition < (position - 1)) && (temp != nullptr))
	{
		currPosition++;
		temp = temp->next;
	}
	if ((temp == nullptr) || (temp->next == nullptr)) // position was too high
		return false;
	nodePtr oldNode = temp->next; // hold the node to remove
	temp->next = oldNode->next; // bypass the old node removing it from the list
	if (tail == oldNode) // check to see if we're removing the last node.
		tail = temp; // move tail to the new end
	delete oldNode; // remove old  node from memory to prevent leak
	return true;
}

void LinkedListWithTail::printList(ostream &outputStream) const
{
	nodePtr temp = head;
	while (temp != nullptr)
	{
		outputStream << temp->item << " ";
		temp = temp->next;
	}
}

ostream& operator << (ostream& outputStream, const LinkedListWithTail& list)
{
	list.printList(outputStream);
	return outputStream;
}

int LinkedListWithTail::getSize() const
{
	int size = 0;
	nodePtr temp = head;
	while (temp != nullptr)
	{
		size++;
		temp = temp->next;
	}
	return size;
}

bool LinkedListWithTail::contains(const elementTypeLinkedListWithTail& e)
{
	nodePtr temp = head;
	while (temp != nullptr)
	{
		if (temp->item == e)
			return true;
		temp = temp->next;
	}
	return false;
}

bool LinkedListWithTail::isEmpty() const
{
	return head == nullptr;
}

int LinkedListWithTail::getPosition(const elementTypeLinkedListWithTail& e)
{
	int location = 0;
	nodePtr temp = head;
	while ((temp != nullptr) && (temp->item != e))
	{
		location++;
		temp = temp->next;
	}
	return ((temp == nullptr) ? -1 : location);
}


//elementTypeLinkedListWithTail LinkedListWithTail::retrieve(int position)
//{
//	int location = 0;
//	nodePtr temp = head;
//	while ((temp != nullptr) && (location != position))
//	{
//		location++;
//		temp = temp->next;
//	}
//	return (temp->item);
//}