#include "ArrayBasedList.h"
#include<iostream>
#include<fstream>
#include<string>
using namespace std;

ArrayBasedList::ArrayBasedList() // uses DEFAULT_SIZE
{
	listSize = 0; // the list starts empty
	capacity = DEFAULT_CAPACITY;
	list = new ArrayBasedListElementType[capacity];
}

ArrayBasedList::ArrayBasedList(int startCapacity)
{
	if (startCapacity <= 0)
	{
		cerr << "Start capacity is not positive.";
		exit(1);
	}
	listSize = 0; // the list starts empty
	capacity = startCapacity;
	list = new ArrayBasedListElementType[capacity];
}

ArrayBasedList::ArrayBasedList(const ArrayBasedList& sourceObject) // copy constructor.
{
	listSize = sourceObject.listSize; // the list starts at the size of the parameter object
	capacity = sourceObject.capacity;
	list = new ArrayBasedListElementType[capacity];
	for (int i = 0; i < listSize; i++)
	{
		list[i] = sourceObject.list[i];
	}
}

ArrayBasedList::~ArrayBasedList() // destructor
{
	delete[] list;
}

ArrayBasedList& ArrayBasedList::operator = (const ArrayBasedList& sourceObject)
{
	if (this == &sourceObject)
		return *this;
	delete[] list;
	listSize = sourceObject.listSize; // the list starts at the size of the parameter object
	capacity = sourceObject.capacity;
	list = new ArrayBasedListElementType[capacity];
	for (int i = 0; i < listSize; i++)
	{
		list[i] = sourceObject.list[i];
	}
	return *this;
}


bool ArrayBasedList::addToEnd(ArrayBasedListElementType elt)
{
	return insert(elt, listSize);
}

bool ArrayBasedList::insert(ArrayBasedListElementType elt, int position)
{
	if ((position < 0) || (position > listSize))
		return false;
	if (listSize == capacity) // must make the array larger
	{
		capacity = capacity + DEFAULT_CAPACITY;
		ArrayBasedListElementType* tempArray = new ArrayBasedListElementType[capacity];
		for (int i = 0; i < listSize; i++)
		{
			tempArray[i] = list[i];
		}
		delete[] list;
		list = tempArray;
		tempArray = nullptr;
	} // end of making the array larger
	for (int i = listSize; i > position; i--) // this actually inserts
	{
		list[i] = list[i - 1];
	}
	list[position] = elt;
	listSize++;
	return true;
}

void ArrayBasedList::printList() const
{
	for (int i = 0; i < listSize; i++)
	{
		cout << i << ": " << list[i] << endl;
	}
}


int ArrayBasedList::getCapacity() const
{
	return capacity;
}
int ArrayBasedList::getListSize() const
{
	return listSize;
}
const ArrayBasedListElementType& ArrayBasedList::operator[] (int position)
{
	if ((position < 0) || (position >= listSize))
	{
		cerr << "[] position out of list range.\n";
		exit(1);
	}
	return list[position];
}

