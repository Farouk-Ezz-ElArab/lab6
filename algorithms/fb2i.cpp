// FB-2i: same as FB-1, but the queue number i has quantum 2^i.
#include <map>
#include <queue>
#include "scheduler.h"
using namespace std;

Result fb2i(const vector<Process>& p) {
    int n = p.size();
    Result r;
    r.finish.assign(n, 0);
    vector<int> left(n);
    for (int i = 0; i < n; i++) left[i] = p[i].service;

    map<int, queue<int>> queues;   // queue number -> waiting processes
    int cur = -1, level = 0;
    int used = 0;                  // time units used of the current quantum
    int finished = 0;

    for (int t = 0; finished < n; t++) {
        for (int i = 0; i < n; i++)
            if (p[i].arrival == t) queues[0].push(i);

        if (cur != -1 && used == (1 << level)) {   // quantum over
            bool othersWaiting = false;
            for (auto& q : queues)
                if (!q.second.empty()) othersWaiting = true;
            if (othersWaiting) level++;
            queues[level].push(cur);
            cur = -1;
        }
        if (cur == -1) {                   // take from the highest non-empty queue
            for (auto& q : queues) {
                if (q.second.empty()) continue;
                level = q.first;
                cur = q.second.front();
                q.second.pop();
                used = 0;
                break;
            }
        }

        r.run.push_back(cur);
        if (cur != -1) {
            used++;
            if (--left[cur] == 0) {
                r.finish[cur] = t + 1;
                finished++;
                cur = -1;
            }
        }
    }
    return r;
}
