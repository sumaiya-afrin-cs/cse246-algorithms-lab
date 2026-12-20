/*
 * Problem 04: Quick Sort Pivot Comparison
 *
 * Implement quick sort using four pivot positions:
 * first, last, middle and random.
 *
 * Count and compare the number of element
 * comparisons performed for each pivot strategy.
 */

#include <iostream>
#include <vector>
#include <utility>
#include <random>
using namespace std;

mt19937 generator(42);

int partitionArray(vector<int>& arr, int low, int high,
                   int type, long long& comparisons)
{
    int pivotIndex = high;

    if (type == 0)
        pivotIndex = low;
    else if (type == 2)
        pivotIndex = low + (high - low) / 2;
    else if (type == 3)
        pivotIndex = uniform_int_distribution<int>(low, high)(generator);

    swap(arr[pivotIndex], arr[high]);

    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        comparisons++;

        if (arr[j] <= pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);

    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high,
               int type, long long& comparisons)
{
    if (low >= high)
        return;

    int p = partitionArray(arr, low, high,
                           type, comparisons);

    quickSort(arr, low, p - 1, type, comparisons);
    quickSort(arr, p + 1, high, type, comparisons);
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

    long long comparisons[4] = {0};

    vector<int> sortedArray;

    for (int type = 0; type < 4; type++)
    {
        vector<int> temp = arr;

        quickSort(temp, 0, n - 1,
                  type, comparisons[type]);

        sortedArray = temp;
    }

    cout << "Sorted Array: ";
    printArray(sortedArray);

    cout << "First pivot comparisons: "
         << comparisons[0] << endl;

    cout << "Last pivot comparisons: "
         << comparisons[1] << endl;

    cout << "Middle pivot comparisons: "
         << comparisons[2] << endl;

    cout << "Random pivot comparisons: "
         << comparisons[3] << endl;

    return 0;
}