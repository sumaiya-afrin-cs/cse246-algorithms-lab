/*
 * Problem 03: Activity Selection
 *
 * Given a list of activities with their start
 * and finish times, select the maximum number
 * of non-overlapping activities.
 *
 * Use the greedy strategy of selecting the
 * activity with the earliest finish time.
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Activity
{
    int id;
    int start;
    int finish;
};

bool compare(Activity a, Activity b)
{
    return a.finish < b.finish;
}

int main()
{
    int n;
    cin >> n;

    if (n <= 0)
        return 0;

    vector<Activity> activities(n);

    for (int i = 0; i < n; i++)
    {
        activities[i].id = i + 1;

        cin >> activities[i].start
            >> activities[i].finish;
    }

    stable_sort(activities.begin(),
                activities.end(), compare);

    int count = 0;
    int lastFinish = 0;

    cout << "Selected Activities:";

    for (int i = 0; i < n; i++)
    {
        if (count == 0 ||
            activities[i].start >= lastFinish)
        {
            cout << " A" << activities[i].id;

            lastFinish = activities[i].finish;
            count++;
        }
    }

    cout << endl;
    cout << "Total Activities: " << count << endl;

    return 0;
}