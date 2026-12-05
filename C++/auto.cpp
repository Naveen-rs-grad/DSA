#include<iostream>
#include<bits/stdc++.h>
using namespace std;

/*
    Auto - It tells the C++ compiler: “Determine the type from the expression used to initialize this variable.”
*/

void auto_ptr_operartion(auto value)
{
    int mod_element = 10;
    auto copy = value; // Value is copied
    auto& ref = value; // ref refers to original value
    auto* ptr = &value; // ref is a pointer to original value

    copy = 10;
    ref = 20;
    *ptr = 30;

    cout << copy << " "<< ref << " " << *ptr << " "<<endl;
}

int main()
{
    auto count = 10;      // int
    auto voltage = 3.3;   // double
    auto gain = 3.3f;     // float
    auto letter = 'A';    // char
    auto ready = true;    // bool

    auto result = 5 / 2;  // int: 2

    auto_ptr_operartion(result);

    cout<<"Result:" <<result<<endl;

    return 0;
}

/*
    OUTPUT:
    10 30 30 
    Result:2
*/