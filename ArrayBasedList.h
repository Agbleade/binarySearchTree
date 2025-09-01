#pragma once
#include<iostream>
#include<fstream>
#include<string>
#include"LinkedListWithTail.h"
using namespace std;

typedef LinkedListWithTail ArrayBasedListElementType;

const int DEFAULT_CAPACITY = 100;

class ArrayBasedList
{
private:
	ArrayBasedListElementType* list;
	int capacity;
	int listSize;

public:
	ArrayBasedList(); // uses DEFAULT_SIZE
	ArrayBasedList(int startCapacity);
	ArrayBasedList(const ArrayBasedList& sourceObject); // copy constructor.
	~ArrayBasedList(); // destructor
	ArrayBasedList& operator = (const ArrayBasedList& sourceObject);

	bool insert(ArrayBasedListElementType elt, int position);
	bool addToEnd(ArrayBasedListElementType elt);

	void printList() const;
	int getCapacity() const;
	int getListSize() const;
	const ArrayBasedListElementType& operator[] (int position);
};