// HRRN: among the arrived processes, the one with the highest response ratio
// runs to completion.   ratio = (waiting time + service time) / service time
#include "scheduler.h"
using namespace std;

Result hrrn(const vector<Process>& p) {
    int n = p.size();
    Result r;
    r.finish.assign(n, 0);
    vector<bool> done(n, false);

    int t = 0, finished = 0;
    while (finished < n) {
        int pick = -1;
        double bestRatio = 0;
        for (int i = 0; i < n; i++) {
            if (done[i] || p[i].arrival > t) continue;
            double ratio = (double)(t - p[i].arrival + p[i].service) / p[i].service;
            if (pick == -1 || ratio > bestRatio) {
                pick = i;
                bestRatio = ratio;
            }
        }

        if (pick == -1) {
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
