/* 
 * File:   SimpleVector.h
 * Author: Dr. Mark E. Lehr
 * Created on June 1st, 2021, 7:50 AM
 * Purpose:  To Test and Modify the Simple Vector
 */

// SimpleVector class template
#ifndef SIMPLEVECTOR_H
#define SIMPLEVECTOR_H
#include <iostream>
#include <new>       // Needed for bad_alloc exception
#include <cstdlib>   // Needed for the exit function
using namespace std;

template<class T>
class SimpleVector {
private:
    T *aptr; // To point to the allocated array
    int arraySize; // Number of elements in the array
    void memError(); // Handles memory allocation errors
    void subError(); // Handles subscripts out of range

    T *alloc(size_t); // Allocates memory and throws an error if unsuccessful
public:
    // Default constructor
    SimpleVector() {
        aptr = nullptr;
        arraySize = 0;
    }

    // Constructor declaration
    SimpleVector(int);

    // Copy constructor declaration
    SimpleVector(const SimpleVector &);

    // Destructor declaration
    ~SimpleVector();

    // Accessor to return the array size
    int size() const { return arraySize; }

    // Accessor to return a specific element
    T getElementAt(int position);

    // Overloaded [] operator declaration
    T &operator[](const int &);

    // My custom push_back method
    void push_back(const T &);

    // My custom pop_back method
    T pop_back();

    // Gets a random value
    T randVal();

    // Fills the vector with random elements
    void fillVec();

    // Prints the vector
    void prntVec(char = 10);
};

// My custom memory allocator
template<class T>
T *SimpleVector<T>::alloc(size_t size) {
    try {
        T *newArry = new T [size];
        return newArry;
    } catch (bad_alloc) {
        memError();
        // Should never reach this line
        return nullptr;
    }
}


//***********************************************************
// Constructor for SimpleVector class. Sets the size of the *
// array and allocates memory for it.                       *
//***********************************************************

template<class T>
SimpleVector<T>::SimpleVector(int s) {
    arraySize = s;
    // Allocate memory for the array.
    try {
        aptr = new T [s];
    } catch (bad_alloc) {
        memError();
    }

    // Initialize the array.
    for (int count = 0; count < arraySize; count++)
        *(aptr + count) = 0;
}

//*******************************************
// Copy Constructor for SimpleVector class. *
//*******************************************

template<class T>
SimpleVector<T>::SimpleVector(const SimpleVector &obj) {
    // Copy the array size.
    arraySize = obj.arraySize;

    // Allocate memory for the array.
    aptr = new T [arraySize];
    if (aptr == 0)
        memError();

    // Copy the elements of obj's array.
    for (int count = 0; count < arraySize; count++)
        *(aptr + count) = *(obj.aptr + count);
}

//**************************************
// Destructor for SimpleVector class.  *
//**************************************

template<class T>
SimpleVector<T>::~SimpleVector() {
    if (arraySize > 0)
        delete [] aptr;
}

//*******************************************************
// memError function. Displays an error message and     *
// terminates the program when memory allocation fails. *
//*******************************************************

template<class T>
void SimpleVector<T>::memError() {
    cout << "ERROR:Cannot allocate memory.\n";
    exit(EXIT_FAILURE);
}

//***********************************************************
// subError function. Displays an error message and         *
// terminates the program when a subscript is out of range. *
//***********************************************************

template<class T>
void SimpleVector<T>::subError() {
    cout << "ERROR: Subscript out of range.\n";
    exit(EXIT_FAILURE);
}

//*******************************************************
// getElementAt function. The argument is a subscript.  *
// This function returns the value stored at the sub-   *
// cript in the array.                                  *
//*******************************************************

template<class T>
T SimpleVector<T>::getElementAt(int sub) {
    if (sub < 0 || sub >= arraySize)
        subError();
    return aptr[sub];
}

//*******************************************************
// Overloaded [] operator. The argument is a subscript. *
// This function returns a reference to the element     *
// in the array indexed by the subscript.               *
//*******************************************************

template<class T>
T &SimpleVector<T>::operator[](const int &sub) {
    if (sub < 0 || sub >= arraySize)
        subError();
    return aptr[sub];
}

template<class T>
void SimpleVector<T>::push_back(const T &item) {
    T *newArry = alloc(++arraySize);
    for (size_t i{0}; i < arraySize - 1; i++)
        newArry[i] = aptr[i];
    newArry[arraySize - 1] = item;
    delete []aptr;
    aptr = newArry;
}

template<class T>
T SimpleVector<T>::pop_back() {
    if (arraySize <= 0)
        subError();

    T toRet = aptr[arraySize - 1];

    if (arraySize > 1) {
        T *newArry = alloc(--arraySize);
        for (size_t i{0}; i < arraySize; i++)
            newArry[i] = aptr[i];
        delete []aptr;
        aptr = newArry;
    } else {
        delete []aptr;
        aptr = nullptr;
    }

    return toRet;
}

template<class T>
T SimpleVector<T>::randVal() {
    return rand() % 26 + 65;
}

template<class T>
void SimpleVector<T>::fillVec() {
    for (size_t i{0}; i < arraySize; i++)
        aptr[i] = randVal();
}

template<class T>
void SimpleVector<T>::prntVec(char perLine) {
    cout << endl;
    for (size_t i{0}; i < arraySize; i++) {
        cout << aptr[i] << " ";
        if (i % perLine == (perLine - 1))
            cout << endl;
    }
    cout << endl;
}
#endif
