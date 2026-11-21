/*
 * File:   main.cpp
 * Author: Dr. Mark E. Lehr
 * Modified By: Anthony Morales
 * Created on June 1st, 2021, 7:50 AM
 * Modified on November 19, 2026, 5:12 PM
 * Purpose:  To Test and Modify the Simple Vector
 */

//System Libraries
#include <iostream>
using namespace std;

//User Libraries
#include "SimpleVector.h"

//Global Constants

//Function prototypes

//Execution Begins Here
int main(int argc, char **argv) {
    //Declare Variables
    unsigned char size = 100;
    SimpleVector<unsigned char> sv(size);

    //Fill the Vector
    sv.fillVec();

    //Prchar the Vector
    cout << "Original Random Dynamic Array derived Simple Vector" << endl;
    sv.prntVec();

    //Copy the Vector
    SimpleVector<unsigned char> copysv(sv);

    //Print the Vector
    cout << "Copied Random Dynamic Array derived Simple Vector" << endl;
    copysv.prntVec();;

    cout << "Push 10 characters to the simple vector\n";
    for (size_t i{0}; i < 10; i++) {
        cout << "Pushing character " << i + 1 << ":\n";
        sv.push_back(sv.randVal());
        cout << "New Vector Size: " << sv.size() << '\n';
        cout << "New Vector State:\n";
        sv.prntVec();
        cout << '\n';
    }


    cout << "Pop 10 characters from the end of the simple vector\n";
    for (size_t i{0}; i < 10; i++) {
        cout << "Popping character " << i + 1 << ", returned character: " << sv.pop_back() << '\n';
        cout << "New Vector Size: " << sv.size() << '\n';
        cout << "New Vector State:\n";
        sv.prntVec();
        cout << '\n';
    }

    cout << "\n";
    cout << "Instantiating a simple vector of integers\n";
    SimpleVector<int> svInt(size);
    svInt.fillVec();
    cout << "Initial vector state:\n";
    svInt.prntVec();

    cout << "Push 10 integers to the simple vector\n";
    for (size_t i{0}; i < 10; i++) {
        cout << "Pushing integer " << i + 1 << ":\n";
        svInt.push_back(svInt.randVal());
        cout << "New Vector Size: " << svInt.size() << '\n';
        cout << "New Vector State:\n";
        svInt.prntVec();
        cout << '\n';
    }


    cout << "Pop 10 integers from the end of the simple vector\n";
    for (size_t i{0}; i < 10; i++) {
        cout << "Popping integer " << i + 1 << ", returned integer: " << svInt.pop_back() << '\n';
        cout << "New Vector Size: " << svInt.size() << '\n';
        cout << "New Vector State:\n";
        svInt.prntVec();
        cout << '\n';
    }

    return 0;
}
