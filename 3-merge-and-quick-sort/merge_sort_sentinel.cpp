/*
 * Problem 01: Merge Sort Using Sentinel Values
 *
 * Implement merge sort using sentinel values
 * to simplify the merging process.
 * Display the original array and the array
 * sorted in descending order.
 */

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

void merge(vector<int>& arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<long long> L(n1 + 1);
    vector<long long> R(n2 + 1);

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    L[n1] = LLONG_MIN;
    R[n2] = LLONG_MIN;

    int i = 0, j = 0;

    for (int k = left; k <= right; k++)
    {
        if (L[i] >= R[j])
            arr[k] = L[i++];
        else
            arr[k] = R[j++];
    }
}

void mergeSort(vector<int>& arr, int left, int right)
{
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);

    merge(arr, left, mid, right);
}

void printArray(const vector<int>& arr)
{
    for (int i = 0; i < arr.size(); i++)
    {
        if (i > 0)
            cout << " ";

        cout << arr[i];
    }

    cout << endl;
}

int main()
{
    int n;
    cin >> n;

    if (n <= 0)
        return 0;

    vector<int> arr(n);

    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "Original Array: ";
    printArray(arr);

    mergeSort(arr, 0, n - 1);

    cout << "Sorted Array: ";
    printArray(arr);

    return 0;
}