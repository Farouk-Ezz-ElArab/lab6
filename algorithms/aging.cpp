// Aging (Xinu style). The scheduler runs every q time units and each time:
//   1. adds 1 to the priority of every process in the ready list,
//   2. resets the process that just ran to its initial priority,
//   3. runs the ready process with the highest priority
//      (on a tie, the one that has waited longest in the list).
// Processes never finish, so we simulate only up to the last instant.
#include "scheduler.h"
using namespace std;

Result aging(const vector<Process>& p, int q, int last) {
    int n = p.size();
    Result r;
    r.finish.assign(n, last + 1);      // nobody finishes inside the timeline
    vector<int> pri(n, 0);
    vector<int> ready;                 // in the order they entered the list

    int cur = -1;
    int used = 0;
    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++)
            if (p[i].arrival == t) {
                pri[i] = p[i].priority;
                ready.push_back(i);
            }

        if (cur == -1 || used == q) {  // scheduler is called
            for (int i : ready) pri[i]++;
            if (cur != -1) {
                pri[cur] = p[cur].priority;
                ready.push_back(cur);
            }

            int best = -1;             // traverse the whole ready list
            for (int k = 0; k < (int)ready.size(); k++)
                if (best == -1 || pri[ready[k]] > pri[ready[best]]) best = k;

            cur = -1;
            if (best != -1) {
                cur = ready[best];
                ready.erase(ready.begin() + best);
            }
            used = 0;
        }

        r.run.push_back(cur);
        if (cur != -1) used++;
    }
    return r;
}
