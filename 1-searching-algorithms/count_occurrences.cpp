/*
 * Problem 02: Count Occurrences
 *
 * Given a sorted array and a target value,
 * use binary search to count how many times
 * the target value appears in the array.
 */

#include <iostream>
#include <vector>
using namespace std;

int findFirst(const vector<int>& arr, int x)
{
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;
    int result = -1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] == x)
        {
            result = mid;
            high = mid - 1;
        }
        else if (arr[mid] < x)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return result;
}

int findLast(const vector<int>& arr, int x)
{
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;
    int result = -1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] == x)
        {
            result = mid;
            low = mid + 1;
        }
        else if (arr[mid] < x)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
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

    int first = findFirst(arr, x);
    int last = findLast(arr, x);
    int count = 0;

    if (first != -1)
    {
        count = last - first + 1;
    }

    cout << "Number appears " << count << " times" << endl;

    return 0;
}