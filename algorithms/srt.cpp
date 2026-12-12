// SRT: at every time unit, the arrived process with the least remaining time runs.
#include "scheduler.h"
using namespace std;

Result srt(const vector<Process>& p) {
    int n = p.size();
    Result r;
    r.finish.assign(n, 0);
    vector<int> left(n);
    for (int i = 0; i < n; i++) left[i] = p[i].service;

    int finished = 0;
    for (int t = 0; finished < n; t++) {
        int pick = -1;
        for (int i = 0; i < n; i++)
            if (left[i] > 0 && p[i].arrival <= t && (pick == -1 || left[i] < left[pick]))
                pick = i;

        r.run.push_back(pick);
        if (pick != -1 && --left[pick] == 0) {
            r.finish[pick] = t + 1;
            finished++;
        }
    }
    return r;
}
