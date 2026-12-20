/*
    Count all the subsequence sums which results in K

    for eg : arr [1,2,1], k = 2;
    output : 2 ([1,1], [2])
*/

#include <iostream>
#include <bits/stdc++.h>
using namespace std;

int subsequence_sum(int index, int sum, int target, int arr[], int n)
{
    if(index == n)
    {
        if(sum == target)
        {
            return 1;
        }
        return 0;
    }

    sum+=arr[index]; //pick
    int l =subsequence_sum(index + 1, sum, target, arr, n);

    sum-=arr[index]; //not pick
    int r = subsequence_sum(index + 1, sum, target, arr, n);

    return l + r;
}

int main()
{
    int arr[] = {1,2,1};

    int count = subsequence_sum(0, 0, 2, arr, 3);

    cout<<count<<endl;
    

    return 0;
}