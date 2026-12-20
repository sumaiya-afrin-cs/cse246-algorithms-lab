/*
 * Problem 03: Longest Silent Period
 *
 * A security system records events as 0 (no activity)
 * and 1 (activity).
 *
 * Using linear traversal, find the longest continuous
 * sequence of zeros. Display its length, starting
 * index and ending index.
 */

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int n;
    cin >> n;

    if (n <= 0)
        return 0;

    vector<int> arr(n);

    for (int i = 0; i < n; i++)
        cin >> arr[i];

    int currentLength = 0;
    int maxLength = 0;
    int startIndex = -1;
    int endIndex = -1;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] == 0)
        {
            currentLength++;

            if (currentLength > maxLength)
            {
                maxLength = currentLength;
                startIndex = i - currentLength + 1;
                endIndex = i;
            }
        }
        else
        {
            currentLength = 0;
        }
    }

    if (maxLength > 0)
    {
        cout << "Longest silent period length = "
             << maxLength
             << " (from index " << startIndex
             << " to " << endIndex << ")" << endl;
    }
    else
    {
        cout << "No silent period found." << endl;
    }

    return 0;
}