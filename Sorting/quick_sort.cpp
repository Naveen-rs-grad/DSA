/*
    QUICK SORT:

    Same complexity as merge sort, but the space compexity is 0(1) + Recursion stack space

    eg : [4,6,2,5,7,9,1,3]

    Step 1: Pick a pivot (any element)
    Step 2: After picking, place in the correct place (eg : correct place of 9 is the last)
    Step 3: Smaller on the left and larger on the right


    eg : 4,6,2,5,7,9,1,3
    Pivot element : 4
    correct position is 3

    2 1 3 4 6 5 7 9
    after placing 4 at the right place and at the left of 4, the elements less than 4 go to left and other go to right
    then take left and right and do the same

    picking pivot is easy but how do you place in correct position 

    pseudo code:
    low = start of array, high = end of array
    Pivot = a[low]

    take i as low and j as high

    Go through the steps, we took pivot as 4 and figire out a element greater than pivot
    is 4>4?
    is 6>4? -> stop here, i is here

    go to last (j) and check for first element smaller than the pivot
    3<4 > -> stop here, j is here

    now you need to swap(a[i], a[j])

    loop until j crosses i and that is the pivot position

    the current index of the pivot places is the partion index, left and right are unsorted

*/


#include <iostream>
#include <bits/stdc++.h>
using namespace std;

int Partition(vector<int> &ds, int low, int high)
{
    int pivot = ds[low];
    int i = low;
    int j = high;
    while(i<j){
        while(ds[i] <= pivot && i<=high-1) //For finding the first element which is greater than the pivot so that we swap later
        {
            i++;
        }

        while(ds[j] > pivot && j>=low+1) //For finding the first element which is smaller than the pivot so that we swap later
        {
            j--;
        }

        if(i<j)
        {
            swap(ds[i], ds[j]);
        }
    }

    //the loop end when j crosses i which means we have crossed the index where the pivot is intended to be placed
    swap(ds[low], ds[j]); //swapping the pivot element in the intended index
    return j;
}

void QuickSort(vector<int> &ds, int low, int high)
{
    if(low<high)
    {
        int partion_idx = Partition(ds, low, high);
        QuickSort(ds, low, partion_idx-1);
        QuickSort(ds, partion_idx + 1, high);
    }
}



int main()
{

    vector<int> v = {3,1,2,4,1,5,2,6,4};

    for(auto it: v)
    {
        cout<<it<<" ";
    }
    cout<<endl;

    QuickSort(v, 0, v.size()-1);

    for(auto it: v)
    {
        cout<<it<<" ";
    }

    return 0;
}