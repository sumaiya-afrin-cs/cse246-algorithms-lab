/*
 * Problem 03: Minimum Coin Change
 *
 * Given a set of coin denominations and a target
 * amount, find the minimum number of coins required
 * to make that amount using dynamic programming.
 *
 * Each denomination has an unlimited supply.
 * Display the selected coins and minimum coin count.
 */

#include <iostream>
#include <algorithm>
#include <functional>
using namespace std;

const int MAX_COINS = 100;
const int MAX_AMOUNT = 10000;
const int INF = 1000000000;

int dp[MAX_AMOUNT + 1];
int selectedCoin[MAX_AMOUNT + 1];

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

    sort(coins, coins + n, greater<int>());

    dp[0] = 0;

    for (int i = 1; i <= target; i++)
    {
        dp[i] = INF;
        selectedCoin[i] = -1;
    }

    for (int amount = 1; amount <= target; amount++)
    {
        for (int i = 0; i < n; i++)
        {
            if (coins[i] <= amount &&
                dp[amount - coins[i]] != INF)
            {
                if (dp[amount - coins[i]] + 1 < dp[amount])
                {
                    dp[amount] = dp[amount - coins[i]] + 1;
                    selectedCoin[amount] = coins[i];
                }
            }
        }
    }

    if (dp[target] == INF)
    {
        cout << "Target amount cannot be formed." << endl;
        return 0;
    }

    cout << "Coins Used:";

    int remaining = target;

    while (remaining > 0)
    {
        int coin = selectedCoin[remaining];

        cout << " " << coin;
        remaining -= coin;
    }

    cout << endl;
    cout << "Minimum Coins: " << dp[target] << endl;

    return 0;
}