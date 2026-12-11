/*
    Subsequence : contiguous / non- continuos parts of array whcih follows the order

    Input : 1,3,2

    Output: 
    1 3 2 
    1 3 
    1 2 
    1 
    3 2 
    3 
    2 

    The trick is , consider _ _ _ locations
    answer will be like 
    pick all -> _ _ _ 
    Pick first two -> _ _ x
    Pick first and last -> _ x _
    .
    .
    .

*/

#include<iostream>
#include<bits/stdc++.h>

using namespace std;

#define MAX_ELEMENTS 3

void subsequence(int index, vector<int> v,vector<int> result)
{
    //Base condition
    if(index>= MAX_ELEMENTS)
    {
        for(auto it : result)
        {
            cout<<it<< " ";
        }
        cout<<endl;
        return;
    }

    //Pick the element and proceeed
    result.push_back(v[index]);
    subsequence(index + 1, v, result);

    //Dont pick the element - backtrack and proceed
    result.pop_back();
    subsequence(index + 1, v, result);
}


int main()
{
    vector<int> v;
    v.push_back(1);
    v.push_back(3);
    v.push_back(2);
    // v.push_back(4);

    vector<int> result;

    subsequence(0, v, result);

    return 0;
}
