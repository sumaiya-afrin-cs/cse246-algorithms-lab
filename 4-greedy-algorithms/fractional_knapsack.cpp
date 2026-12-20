/*
 * Problem 05: Fractional Knapsack
 *
 * Given items with specific weights and values,
 * maximize the total value within a fixed
 * knapsack capacity.
 *
 * Items can be selected fully or partially.
 * Select items greedily in decreasing order
 * of their value-to-weight ratios.
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

struct Item
{
    int id;
    int weight;
    int value;
    double ratio;
};

bool compare(Item a, Item b)
{
    return a.ratio > b.ratio;
}

int main()
{
    int n, capacity;
    cin >> n;

    if (n <= 0)
        return 0;

    vector<Item> items(n);

    for (int i = 0; i < n; i++)
    {
        items[i].id = i + 1;

        cin >> items[i].weight
            >> items[i].value;

        if (items[i].weight <= 0)
            return 0;

        items[i].ratio =
            static_cast<double>(items[i].value)
            / items[i].weight;
    }

    cin >> capacity;

    stable_sort(items.begin(), items.end(), compare);

    double totalValue = 0;

    for (int i = 0; i < n && capacity > 0; i++)
    {
        if (items[i].weight <= capacity)
        {
            capacity -= items[i].weight;
            totalValue += items[i].value;

            cout << "Item " << items[i].id
                 << ": " << items[i].weight
                 << " taken (full)" << endl;
        }
        else
        {
            int taken = capacity;

            totalValue += taken * items[i].ratio;

            int divisor = gcd(taken, items[i].weight);

            cout << "Item " << items[i].id
                 << ": " << taken << " taken ("
                 << taken / divisor << "/"
                 << items[i].weight / divisor
                 << ")" << endl;

            capacity = 0;
        }
    }

    cout << "Maximum Value: " << totalValue << endl;

    return 0;
}