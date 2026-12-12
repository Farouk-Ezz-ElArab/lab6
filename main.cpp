// Reads the input, runs every requested policy and prints the result.
#include <cstdio>
#include <sstream>
#include "scheduler.h"
using namespace std;

int main() {
    string mode, policyLine;
    int last;
    vector<Process> p;
    readInput(mode, policyLine, last, p);

    stringstream policies(policyLine);
    string token;
    while (getline(policies, token, ',')) {
        int id = 0, q = 1;
        sscanf(token.c_str(), "%d-%d", &id, &q);   // "2-4" -> id 2, q 4

        string title;
        Result r;
        if (id == 1)      { title = "FCFS";                 r = fcfs(p); }
        else if (id == 2) { title = "RR-" + to_string(q);   r = rr(p, q); }
        else if (id == 3) { title = "SPN";                  r = spn(p); }
        else if (id == 4) { title = "SRT";                  r = srt(p); }
        else if (id == 5) { title = "HRRN";                 r = hrrn(p); }
        else if (id == 6) { title = "FB-1";                 r = fb1(p); }
        else if (id == 7) { title = "FB-2i";                r = fb2i(p); }
        else if (id == 8) { title = "Aging";                r = aging(p, q, last); }

        if (mode == "trace")
            printTrace(title, p, r, last);
        else if (id != 8)              // Aging has no service times, so no stats
            printStats(title, p, r);
    }
    return 0;
}
