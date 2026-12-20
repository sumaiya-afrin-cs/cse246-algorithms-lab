/*
 * Problem 01: Insert a New Book
 *
 * A library maintains books in ascending order of ID.
 * A new book was mistakenly placed at the end.
 * Use insertion sort to place it in the correct position.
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

    vector<int> books(n);

    for (int i = 0; i < n; i++)
        cin >> books[i];

    int key = books[n - 1];
    int j = n - 2;

    while (j >= 0 && books[j] > key)
    {
        books[j + 1] = books[j];
        j--;
    }

    books[j + 1] = key;

    cout << "Books after insertion:";

    for (int i = 0; i < n; i++)
        cout << " " << books[i];

    cout << endl;

    return 0;
}