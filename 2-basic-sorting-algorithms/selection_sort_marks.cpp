/*
 * Problem 06: Arrange Student Marks
 *
 * Arrange student marks from lowest to highest
 * using selection sort.
 */

#include <iostream>
#include <vector>
#include <utility>
using namespace std;

int main()
{
    int n;
    cin >> n;

    vector<int> marks(n);

    for (int i = 0; i < n; i++)
        cin >> marks[i];

    for (int i = 0; i < n - 1; i++)
    {
        int minIndex = i;

        for (int j = i + 1; j < n; j++)
        {
            if (marks[j] < marks[minIndex])
                minIndex = j;
        }

        if (minIndex != i)
            swap(marks[i], marks[minIndex]);
    }

    cout << "Rank list:";

    for (int i = 0; i < n; i++)
        cout << " " << marks[i];

    cout << endl;

    return 0;
}