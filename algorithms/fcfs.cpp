// FCFS: the process that arrived first runs to completion.
#include "scheduler.h"
using namespace std;

Result fcfs(const vector<Process>& p) {
    int n = p.size();
    Result r;
    r.finish.assign(n, 0);
    vector<bool> done(n, false);

    int t = 0, finished = 0;
    while (finished < n) {
        int pick = -1;
        for (int i = 0; i < n; i++)
            if (!done[i] && p[i].arrival <= t && (pick == -1 || p[i].arrival < p[pick].arrival))
                pick = i;

        if (pick == -1) {              // nobody has arrived yet
            r.run.push_back(-1);
            t++;
            continue;
        }
        for (int k = 0; k < p[pick].service; k++) r.run.push_back(pick);
        t += p[pick].service;
        r.finish[pick] = t;
        done[pick] = true;
        finished++;
    }
    return r;
}
