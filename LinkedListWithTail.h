#pragma once
#include<iostream>
//#include "Labyrinth.h"
using namespace std;

typedef int elementTypeLinkedListWithTail;
//typedef MazeCell* elementTypeLinkedListWithTail;

struct node; // prototype for struct node -- promising that there is a struct called node later in code
typedef node* nodePtr; // give node* the nickname nodePtr because nodePtr is easier to code with.
struct node
{
	elementTypeLinkedListWithTail item;
	nodePtr next;
};

class LinkedListWithTail
{
private:
	nodePtr head;
	nodePtr tail;

	void copyList(const LinkedListWithTail &sourceList);

public:
	LinkedListWithTail(); //**
	LinkedListWithTail(const LinkedListWithTail &sourceList);//**
	LinkedListWithTail& operator = (const LinkedListWithTail &sourceList);//**
	~LinkedListWithTail();//**
	void deleteList();//**

	elementTypeLinkedListWithTail peek() const;//**
	elementTypeLinkedListWithTail peekAtTail() const;//**

	void addAtHead(elementTypeLinkedListWithTail e);//**
	void addAtTail(elementTypeLinkedListWithTail e);//**
	bool insertAt(int position, elementTypeLinkedListWithTail e);//**
	bool removeAtHead();//**
	bool removeAt(int position);//**

	//elementTypeLinkedListWithTail retrieve(int position);

	void printList(ostream &outputStream) const;//**
	friend ostream& operator << (ostream& outputStream, const LinkedListWithTail& list);
	int getSize() const;//**
	bool contains(const elementTypeLinkedListWithTail& e);
	bool isEmpty() const;
	int getPosition(const elementTypeLinkedListWithTail& e);
};
