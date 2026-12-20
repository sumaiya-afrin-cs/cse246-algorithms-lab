/*
 * Problem 01: Greedy Coin Change
 *
 * Given coin denominations of 1, 5, 10 and 25,
 * find the minimum number of coins required
 * to make a given amount.
 *
 * Always select the largest possible coin.
 * Display the selected coins and their total count.
 */

#include <iostream>
#include <algorithm>
#include <functional>
using namespace std;

int main()
{
    int coins[4];
    int amount, count = 0;

    for (int i = 0; i < 4; i++)
        cin >> coins[i];

    cin >> amount;

    sort(coins, coins + 4, greater<int>());

    cout << "Coins used:";

    for (int i = 0; i < 4; i++)
    {
        while (amount >= coins[i])
        {
            amount -= coins[i];
            cout << " " << coins[i];
            count++;
        }
    }

    cout << endl;
    cout << "Minimum Coins: " << count << endl;

    return 0;
}