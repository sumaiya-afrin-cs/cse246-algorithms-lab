/*
 * Problem 01: 0/1 Knapsack
 *
 * Given items with specific weights and values,
 * select items to maximize the total value without
 * exceeding the capacity of a school bag.
 *
 * Each item can be selected only once.
 * Use dynamic programming to determine the selected
 * items, total weight and maximum value.
 */

#include <iostream>
#include <algorithm>
using namespace std;

const int MAX_ITEMS = 100;
const int MAX_CAPACITY = 1000;

int dp[MAX_ITEMS + 1][MAX_CAPACITY + 1];

int main()
{
    int capacity, n;
    cin >> capacity >> n;

    if (n < 0 || n > MAX_ITEMS ||
        capacity < 0 || capacity > MAX_CAPACITY)
        return 0;

    int weight[MAX_ITEMS + 1];
    int value[MAX_ITEMS + 1];

    for (int i = 1; i <= n; i++)
        cin >> weight[i] >> value[i];

    for (int i = 1; i <= n; i++)
    {
        for (int w = 0; w <= capacity; w++)
        {
            dp[i][w] = dp[i - 1][w];

            if (weight[i] <= w)
            {
                dp[i][w] = max(
                    dp[i][w],
                    value[i] + dp[i - 1][w - weight[i]]
                );
            }
        }
    }

    int selected[MAX_ITEMS];
    int count = 0;
    int totalWeight = 0;
    int remaining = capacity;

    for (int i = n; i > 0; i--)
    {
        if (dp[i][remaining] != dp[i - 1][remaining])
        {
            selected[count++] = i;
            totalWeight += weight[i];
            remaining -= weight[i];
        }
    }

    cout << "Selected Items:";

    for (int i = count - 1; i >= 0; i--)
        cout << " Item " << selected[i];

    cout << endl;
    cout << "Total Weight: " << totalWeight << endl;
    cout << "Maximum Value: " << dp[n][capacity] << endl;

    return 0;
}