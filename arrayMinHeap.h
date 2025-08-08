/*practice using heaps*/

#ifndef ARRAYMINHEAP_H
#define ARRAYMINHEAP_H
#include "Creature.h"
#include <cmath>

/*ArrayMinHeap class: implements a min heap using an array of Creature objects*/
class ArrayMinHeap
{
    private:
        Creature* heapArray;
        int capacity;
        int heap_size;

        void swap(Creature*, Creature*);
        int parent(int);
	    int left(int);
	    int right(int);

    public:
        ArrayMinHeap();
        ~ArrayMinHeap();
        void minHeapify(int);
        Creature peek();
        bool remove(string&);
        void insert(Creature);
        void resizeArray();
        bool isEmpty();
        int getNumberOfNodes();
        int getHeight();
        void display();
        void saveToFile(string);
};

//private functions
/*swap function: switches two values passed by reference as parameters*/
void ArrayMinHeap::swap(Creature* x, Creature* y)
{
    Creature z = *x;
    *x = *y;
    *y = z;
}

/*parent function: returns the parent index*/
int ArrayMinHeap::parent(int index)
{
    index = (index - 1) / 2;
    return index;
}

/*left function: returns the left index*/
int ArrayMinHeap::left(int index)
{
    index = (index * 2) + 1;
    return index;
}

/*right function: returns the right index*/
int ArrayMinHeap::right(int index)
{
    index = (index * 2) + 2;
    return index; 
}

//public functions
/*constructor: initializes capacity, heap size, and dynamically 
creates a new array of Creature objects of size capacity*/
ArrayMinHeap::ArrayMinHeap()
{
    this->capacity = 1;
    this->heap_size = 0;
    this->heapArray = new Creature[capacity];
}

/*destructor: deletes the array*/
ArrayMinHeap::~ArrayMinHeap()
{
    delete [] heapArray;
}

/*minHeapify function: makes the heap into a min heap*/
void ArrayMinHeap::minHeapify(int index)
{
    //get the left and right indexes
    int leftI = left(index);
    int rightI = right(index);
    int min = index;

    //if the name in the left index is smaller than the name at the index passed as a parameter 
    //and the left index is smaller than the number of objects in the heap, set min to the left index
    if(heapArray[leftI].getName() < heapArray[index].getName() && leftI < heap_size)
    {
        min = leftI;
    }

    //if the name in the right index is smaller than the name at the index passed as a parameter 
    //and the right index is smaller than the number of objects in the heap, set min to the right index
    if(heapArray[min].getName() > heapArray[rightI].getName() && rightI < heap_size)
    {
        min = rightI;
    }

    //if min was changed, swap the values at min and index, then call minHeapify to continue sorting the array
    if(index != min)
    {
        swap(&heapArray[index], &heapArray[min]);
        minHeapify(index);
    }
}

/*peek function: returns the first object in the array*/
Creature ArrayMinHeap::peek()
{
    return heapArray[0];
}

/*remove function: removes the object at index zero if there's at least one object, 
then returns true. Returns false if there are no objects in the array*/
bool ArrayMinHeap::remove(string& creature)
{
    //if there's only one object in the array
    if(heap_size == 1)
    {
        //set creature to the name of the object being removed
        creature = heapArray[0].getName(); 
        //decrement heap size
        heap_size = heap_size - 1;
        return true;
    }
    //if there's more than one object in the array
    else if(this->heap_size > 1)
    {
        //set creature to the name of the object being removed
        creature = heapArray[0].getName();
        //remove the first element in the array
        heapArray[0] = heapArray[this->heap_size - 1];
        //decrement heap size
        heap_size = heap_size - 1;
        //sort the min heap
        minHeapify(0);
        return true;
    }

    //if there's nothing in the array, return false
    return false;
}

/*insert function: adds a creature into the array*/
void ArrayMinHeap::insert(Creature newCreature)
{
    //check if the array needs to be resized
    if(heap_size >= capacity)
        resizeArray();

    //increment heap size
    heap_size = heap_size + 1;
    //set the index to the last index of the array, then add the new creature to that index
    int index = heap_size - 1;
    heapArray[index] = newCreature;

    //check if the heap is not a min heap
    if(index != 0 && heapArray[parent(index)].getName() > heapArray[index].getName())
    {
        //if the heap is not a min heap, call swap to fix it
        do
        {
            swap(&heapArray[index], &heapArray[parent(index)]);
            index = parent(index);
        }while (index != 0 && heapArray[parent(index)].getName() > heapArray[index].getName());
    }
}

/*resize array function: fix the size of the array if capacity is too small*/
void ArrayMinHeap::resizeArray()
{
    //set a new capacity and dynamically allocate an array of newCapacity size
    int newCapacity = capacity * 2;
    Creature* newHeapArray = new Creature[newCapacity];

    //put the objects from the old array into the new one
    for(int i = 0; i < capacity; i++)
    {
        newHeapArray[i] = heapArray[i];
    }

    //delete the old array, then set it to the new array. Then set the capacity
    delete [] heapArray;
    heapArray = newHeapArray;
    capacity = newCapacity;
}

/*isEmpty function: checks to see if there's anything in the heap*/
bool ArrayMinHeap::isEmpty()
{
    if(this->heap_size == 0)
        return true;
    return false;
}

/*getNumberofNodes function: returns the number of objects in the heapArray*/
int ArrayMinHeap::getNumberOfNodes()
{
    return this->heap_size;
}

/*getHeight function: gets log2 of the number of objects in the array + 1, then rounds that number to a whole number*/
int ArrayMinHeap::getHeight()
{
    int height = ceil(log2(this->heap_size + 1));
    return height;
}

/*display function: prints the names stored in the object at each index*/
void ArrayMinHeap::display()
{
    for(int i = 0; i < heap_size; i++)
    {
        cout << heapArray[i].getName() << "\n";
    }
}

/*saveToFile function: prints the names stored in the object at each index to a file*/
void ArrayMinHeap::saveToFile(string filename)
{
    //open the user designated file
    ofstream outfile;
    outfile.open(filename);

    //get the name for eahc index and print it to the file
    for(int i = 0; i < heap_size; i++)
    {
        cout << heapArray[i].getName() << " was printed to " << filename << "\n";
        outfile << heapArray[i].getName() << "\n";
    }
}

#endif
