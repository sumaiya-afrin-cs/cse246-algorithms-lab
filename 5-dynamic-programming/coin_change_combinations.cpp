/*
 * Problem 04: Count Ways to Make Change
 *
 * Given coin denominations and a target amount,
 * use dynamic programming to count the number
 * of different combinations that form the amount.
 *
 * Each coin has an unlimited supply.
 * Different arrangements of the same coins
 * are considered the same combination.
 */

#include <iostream>
#include <algorithm>
using namespace std;

const int MAX_COINS = 100;
const int MAX_AMOUNT = 10000;

long long dp[MAX_AMOUNT + 1];

int main()
{
    int n, target;
    cin >> n;

    if (n <= 0 || n > MAX_COINS)
        return 0;

    int coins[MAX_COINS];

    for (int i = 0; i < n; i++)
    {
        cin >> coins[i];

        if (coins[i] <= 0)
            return 0;
    }

    cin >> target;

    if (target < 0 || target > MAX_AMOUNT)
        return 0;

    sort(coins, coins + n);

    dp[0] = 1;

    for (int i = 0; i < n; i++)
    {
        if (i > 0 && coins[i] == coins[i - 1])
            continue;

        for (int amount = coins[i]; amount <= target; amount++)
        {
            dp[amount] += dp[amount - coins[i]];
        }
    }

    cout << "Total Number of Combinations: "
         << dp[target] << endl;

    return 0;
}