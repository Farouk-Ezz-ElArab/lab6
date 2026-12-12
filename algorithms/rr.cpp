// Round Robin with quantum q.
// If a process arrives at the same moment another one's quantum ends,
// the new arrival is queued first.
#include <queue>
#include "scheduler.h"
using namespace std;

Result rr(const vector<Process>& p, int q) {
    int n = p.size();
    Result r;
    r.finish.assign(n, 0);
    vector<int> left(n);
    for (int i = 0; i < n; i++) left[i] = p[i].service;

    queue<int> ready;
    int cur = -1;      // process on the CPU (-1 = none)
    int used = 0;      // time units the current process has used of its quantum
    int finished = 0;

    for (int t = 0; finished < n; t++) {
        for (int i = 0; i < n; i++)
            if (p[i].arrival == t) ready.push(i);

        if (cur != -1 && used == q) {      // quantum over: back of the queue
            ready.push(cur);
            cur = -1;
        }
        if (cur == -1 && !ready.empty()) { // CPU free: take the next process
            cur = ready.front();
            ready.pop();
            used = 0;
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
