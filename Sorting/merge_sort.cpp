/*
    Merge sort - divide and merge 

    Divide - hypothetically
    [3,1,2,4,1,5,2,6,4]

    Dry running first divide:
    divide :  [3,1,2,4,1], [5,2,6,4]

    divide : [3,1,2] [4,1]

    divide : [3,1] [2]

    divide : [3] [1]

    merge : [1,3]

    merge : [1,3] [2] -> the 2 arrays are sorted

    merge: [1,1,2,3,4] (divide and merging 4,1 with the merged array)

    merge : [result]

    For merging we use two pointer approach the left and right half are sorted, if left[ptr1] < right[ptr2] then pick the left else right element and move the pointer
    While going down -> divide, while coming up merge

    Timecompexity -> N size array -> divide at each step by n/2 whenever we divide by 2 continoulsy the timplexity is log2(n)
    But usually in recurssion its 2^n -> but here we are dividing n/2 everytime, this gets compensated
    eg: 16 - 16/2 = 8 -> 8/2 = 4 -> 4/2 = 2 -> 2/2 -> 1 <=> log2(16) = 4
    Now how much merge operation is taking -> n
    Total : n x log2n

    pseudo code:

    low = start of array, high = end of array

    Recursive code: 

    MergeSort(arr, low, high)
    {
        mid = (low + high)/2

        MergeSort(arr, low, mid) -> left divide
        MergeSort(arr, mid + 1, high) -> right divide
        Merge(arr, low, mid, high) -> merge left and right
    }

    Base condition: 

    both low and high point to same index at the end of recurssion , we reached the end of division

    if(low>=high) retrun;

    Merge code:

    eg : left_arr = [1,1,2,3,4] , right_arr = [2,4,5,6]

    have a left_ptr = 0, right_ptr = 0

    dry run:

    left_arr[left_ptr] < rigth_arr[right_ptr] -> pick left element and incr left_arr
    //ly for right array

    if there are left over elements, just append it

    use a temp a array to hold the values, here is the catch, the order of temp array , the indexes must match the low to high and store in array


    MERGE SORT (recursive)     arr = [3,1,2,4,1,5,2,6,4]
    mid = left + (right - left) / 2
    L = ms(left, mid)     R = ms(mid+1, right)
    
    1) DIVIDE (going down)
    
                            [3,1,2,4,1,5,2,6,4]
                             /               \
                 [3,1,2,4,1]                    [5,2,6,4]
                  /       \                     /       \
            [3,1,2]        [4,1]           [5,2]         [6,4]
            /    \         /   \           /   \         /   \
        [3,1]     [2]    [4]   [1]       [5]   [2]     [6]   [4]
        /   \
      [3]   [1]
    
    2) CALL ORDER + MERGED RESULT (=> is what the call leaves sorted)
    
    1. ms(0,8) [3,1,2,4,1,5,2,6,4]  =>  [1,1,2,2,3,4,4,5,6]
    |-- L 2. ms(0,4) [3,1,2,4,1]  =>  [1,1,2,3,4]
    |   |-- L 3. ms(0,2) [3,1,2]  =>  [1,2,3]
    |   |   |-- L 4. ms(0,1) [3,1]  =>  [1,3]
    |   |   |   |-- L 5. ms(0,0) [3]  (base case)
    |   |   |   `-- R 6. ms(1,1) [1]  (base case)
    |   |   `-- R 7. ms(2,2) [2]  (base case)
    |   `-- R 8. ms(3,4) [4,1]  =>  [1,4]
    |       |-- L 9. ms(3,3) [4]  (base case)
    |       `-- R 10. ms(4,4) [1]  (base case)
    `-- R 11. ms(5,8) [5,2,6,4]  =>  [2,4,5,6]
        |-- L 12. ms(5,6) [5,2]  =>  [2,5]
        |   |-- L 13. ms(5,5) [5]  (base case)
        |   `-- R 14. ms(6,6) [2]  (base case)
        `-- R 15. ms(7,8) [6,4]  =>  [4,6]
            |-- L 16. ms(7,7) [6]  (base case)
            `-- R 17. ms(8,8) [4]  (base case)
    
    Time : O(n log n)  -> about log n levels, O(n) merge work per level
    Space: O(n) temp array + O(log n) recursion stack
*/

#include <iostream>
#include <bits/stdc++.h>
using namespace std;

void Merger(vector<int> &result, int low, int mid, int high)
{
    vector<int> temp;
    int left_ptr = low;
    int right_ptr = mid + 1;

    while(left_ptr<=mid && right_ptr<=high)
    {
        if(result[left_ptr] <= result[right_ptr])
        {
            temp.push_back(result[left_ptr]);
            left_ptr++;
        }
        else
        {
            temp.push_back(result[right_ptr]);
            right_ptr++;
        }
    }

    while(left_ptr<=mid)
    {
        temp.push_back(result[left_ptr]);
        left_ptr++;
    }

    while(right_ptr<=high)
    {
        temp.push_back(result[right_ptr]);
        right_ptr++;
    }

    for(int i=low,j=0;i<=high;i++,j++)
    {
        result[i] = temp[j];
    }
}

void MergeSort(vector<int> &result, int low, int high)
{
    if(low>=high) return;

    int mid = (low + high)/2;

    MergeSort(result, low,mid);
    MergeSort(result, mid+1, high);
    Merger(result, low,mid,high);

}


int main()
{

    vector<int> v = {3,1,2,4,1,5,2,6,4};

    for(auto it: v)
    {
        cout<<it<<" ";
    }
    cout<<endl;

    MergeSort(v, 0, v.size()-1);

    for(auto it: v)
    {
        cout<<it<<" ";
    }

    return 0;
}