/*
    maps are key value pair data structure(a particular way of organizing data) .Maps are being implemented with the help of red black tree which is a self balancing tree.
    normal maps store keys in stored order
    time complexity of a map majorly depends on the key, if key is of string type it take O(s.size() * logn) n→map ,size s→string that’s because when we try to insert in a red black tree comparison takes place here it is string comparison.
    whereas when the key is a integer data type then the complexity is O(logn)
*/

#include <bits/stdc++.h> // supported in gcc
#include <iostream>
using namespace std;

/*
    Unordered map - entries not sorted
    unordered_map<int, int> m
    m.end()             - get pasts the end iterator    - 0(1)
    m.begin()           - gets the first iterator       - 0(1)
    m.find()            - find a key                    - Best O(1), worst O(N)
    m.size()            - get number of entries         - 0(1)
    m[key]              - Access or insert by key       - Best O(1), worst O(N)
    m.erase(key)        - Delete by key                 - Best O(1), worst O(N)
    m.lower_bound(key)  - Find first key ≥ given key    - Best O(1), worst O(N)
    m.clear()           - Delete all entries            - O(n)
*/
void unordered_map_exe()
{
    unordered_map<int, string> mpp;

    mpp[0] = "Apple";
    mpp[2] = "Qualcomm";
    mpp[3] = "Texas Instruments";
    mpp[1] = "Google";

    cout<<"Unordered Map values : "<<endl;
    for(auto it = mpp.begin();it!=mpp.end();it++)
    {
        cout<<(*it).first << " " <<(*it).second<<endl;
    }
}


/*
    Map - entires are sorted bsed on key
    map<int,int> m
    m.end()             - get pasts the end iterator    - 0(1)
    m.begin()           - gets the first iterator       - 0(1)
    m.find()            - find a key                    - O(log n)
    m.size()            - get number of entries         - 0(1)
    m[key]              - Access or insert by key       - O(log n)
    m.erase(key)        - Delete by key                 - O(log n)
    m.lower_bound(key)  - Find first key ≥ given key    - O(log n)
    m.clear()           - Delete all entries            - O(n)
*/
void map_exe(void)
{
    map<int, string> mpp;

    // Each insertion takes 0(s.size() * logn), s.size() is for the characters in string
    mpp[0] = "Apple";
    mpp[2] = "Qualcomm";
    mpp[3] = "Texas Instruments";
    mpp[1] = "Google";

    cout<<"Map values : "<<endl;

    for(auto it = mpp.begin();it!=mpp.end();it++)
    {
        cout<<(*it).first << " " <<(*it).second<<endl;
    }

    cout<<"entry 1 find"<<endl;
    auto it = mpp.find(1); //finding 0 , O(logn)
    // If map <string,int> O(L log n) worst case—string keys may require comparing up to L characters each

    // find returns the iterator pointer, where first points to key and second points to value
    if(it == mpp.end()) cout <<"No value exits"<<endl;
    else cout<<(*it).first << " " <<(*it).second<<endl;

    cout<<"entry 1 erase"<<endl;
    mpp.erase(1);
    it = mpp.find(1);
    if(it == mpp.end()) cout <<"No value exits"<<endl;
    else cout<<(*it).first << " " <<(*it).second<<endl;

}

int main()
{
    cout<<"-----MAP OPERATION-----"<<endl;
    map_exe();

    cout<<"-----UNORDERED MAP OPERATION-----"<<endl;
    unordered_map_exe();
    return 0;
}

// compile using : g++ map.cpp -o map.exe

/*
    OUTPUT:
    -----MAP OPERATION-----
    Map values : 
    0 Apple
    1 Google
    2 Qualcomm
    3 Texas Instruments
    entry 1 find
    1 Google
    entry 1 erase
    No value exits
    -----UNORDERED MAP OPERATION-----
    Unordered Map values : 
    1 Google
    3 Texas Instruments
    2 Qualcomm
    0 Apple
*/

