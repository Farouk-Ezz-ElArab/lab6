// FB-1: feedback queues where every queue has quantum 1.
// New processes enter queue 0. A process that uses its quantum moves down one
// queue, unless nothing else is waiting (then it stays where it is).
// The CPU always serves the first process of the highest non-empty queue.
#include <map>
#include <queue>
#include "scheduler.h"
using namespace std;

Result fb1(const vector<Process>& p) {
    int n = p.size();
    Result r;
    r.finish.assign(n, 0);
    vector<int> left(n);
    for (int i = 0; i < n; i++) left[i] = p[i].service;

    map<int, queue<int>> queues;   // queue number -> waiting processes
    int cur = -1, level = 0;
    int finished = 0;

    for (int t = 0; finished < n; t++) {
        for (int i = 0; i < n; i++)
            if (p[i].arrival == t) queues[0].push(i);

        if (cur != -1) {                   // quantum (1) is always used up here
            bool othersWaiting = false;
            for (auto& q : queues)
                if (!q.second.empty()) othersWaiting = true;
            if (othersWaiting) level++;
            queues[level].push(cur);
            cur = -1;
        }
        for (auto& q : queues) {           // take from the highest non-empty queue
            if (q.second.empty()) continue;
            level = q.first;
            cur = q.second.front();
            q.second.pop();
            break;
        }

        r.run.push_back(cur);
        if (cur != -1 && --left[cur] == 0) {
            r.finish[cur] = t + 1;
            finished++;
            cur = -1;
        }
    }
    return r;
}
