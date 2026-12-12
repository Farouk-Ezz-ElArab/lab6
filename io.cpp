// Reading the input and printing the trace / statistics.
#include <cstdio>
#include <iostream>
#include "scheduler.h"
using namespace std;

void readInput(string& mode, string& policies, int& last, vector<Process>& p) {
    int n;
    getline(cin, mode);
    getline(cin, policies);
    cin >> last >> n;

    p.resize(n);
    for (Process& x : p) {
        char comma;
        cin >> x.name >> comma >> x.arrival >> comma >> x.service;
        x.priority = x.service;        // for Aging the third column is the priority
    }
}

void printTrace(const string& title, const vector<Process>& p, const Result& r, int last) {
    int n = p.size();
    string line(6 + 2 * last + 2, '-');

    printf("%-6s", title.c_str());
    for (int t = 0; t <= last; t++) printf("%d ", t % 10);
    printf("\n%s\n", line.c_str());

    for (int i = 0; i < n; i++) {
        printf("%-6c", p[i].name);
        for (int t = 0; t < last; t++) {
            char c = ' ';
            if (t < (int)r.run.size() && r.run[t] == i)
                c = '*';                                    // running
            else if (p[i].arrival <= t && t < r.finish[i])
                c = '.';                                    // waiting
            printf("|%c", c);
        }
        printf("| \n");
    }
    printf("%s\n\n", line.c_str());
}

void printStats(const string& title, const vector<Process>& p, const Result& r) {
    int n = p.size();
    double turnSum = 0, normSum = 0;
    vector<int> turn(n);
    vector<double> norm(n);
    for (int i = 0; i < n; i++) {
        turn[i] = r.finish[i] - p[i].arrival;
        norm[i] = (double)turn[i] / p[i].service;
        turnSum += turn[i];
        normSum += norm[i];
    }

    printf("%s\n", title.c_str());
    printf("Process    |");
    for (int i = 0; i < n; i++) printf("  %c  |", p[i].name);
    printf("\nArrival    |");
    for (int i = 0; i < n; i++) printf("%3d  |", p[i].arrival);
    printf("\nService    |");
    for (int i = 0; i < n; i++) printf("%3d  |", p[i].service);
    printf(" Mean|\nFinish     |");
    for (int i = 0; i < n; i++) printf("%3d  |", r.finish[i]);
    printf("-----|\nTurnaround |");
    for (int i = 0; i < n; i++) printf("%3d  |", turn[i]);
    printf("%5.2f|\nNormTurn   |", turnSum / n);
    for (int i = 0; i < n; i++) printf("%5.2f|", norm[i]);
    printf("%5.2f|\n\n", normSum / n);
}
