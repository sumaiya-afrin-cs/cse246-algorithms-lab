/*
 * Problem 01: Ceiling Value
 *
 * Given a sorted array and a target value X,
 * use binary search to find the smallest element
 * greater than or equal to X.
 * Display the ceiling value and its index.
 */

#include <iostream>
#include <vector>
using namespace std;

int findCeiling(const vector<int>& arr, int x)
{
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;
    int result = -1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] >= x)
        {
            result = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }

    return result;
}

int main()
{
    int n, x;
    cin >> n;

    if (n <= 0)
        return 0;

    vector<int> arr(n);

    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cin >> x;

    int index = findCeiling(arr, x);

    if (index != -1)
    {
        cout << "Ceiling value is " << arr[index]
             << " at index " << index << endl;
    }
    else
    {
        cout << "Ceiling value does not exist." << endl;
    }

    return 0;
}