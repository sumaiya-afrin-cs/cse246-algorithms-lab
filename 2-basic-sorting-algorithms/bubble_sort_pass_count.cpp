/*
 * Problem 14: Count Bubble Sort Passes
 *
 * Sort an array using bubble sort and count
 * the total number of passes performed.
 * Stop early if no swaps occur during a pass.
 */

#include <iostream>
#include <vector>
#include <utility>
using namespace std;

int main()
{
    int n;
    cin >> n;

    vector<int> arr(n);

    for (int i = 0; i < n; i++)
        cin >> arr[i];

    int passCount = 0;

    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }

        passCount++;

        if (!swapped)
            break;
    }

    cout << "Sorted array:";

    for (int i = 0; i < n; i++)
        cout << " " << arr[i];

    cout << endl;
    cout << "Total passes: " << passCount << endl;

    return 0;
}