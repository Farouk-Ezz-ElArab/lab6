// Shared declarations for all scheduling policies.
#pragma once
#include <string>
#include <vector>

struct Process {
    char name;
    int arrival;
    int service;
    int priority;   // only used by Aging (it is the third input column)
};

// What every policy returns:
//   run[t]    = index of the process on the CPU during [t, t+1), or -1 if idle
//   finish[i] = time at which process i finishes
struct Result {
    std::vector<int> run;
    std::vector<int> finish;
};

// One function per policy (each in its own .cpp file)
Result fcfs(const std::vector<Process>& p);
Result rr(const std::vector<Process>& p, int q);
Result spn(const std::vector<Process>& p);
Result srt(const std::vector<Process>& p);
Result hrrn(const std::vector<Process>& p);
Result fb1(const std::vector<Process>& p);
Result fb2i(const std::vector<Process>& p);
Result aging(const std::vector<Process>& p, int q, int last);

// Input / output (io.cpp)
void readInput(std::string& mode, std::string& policies, int& last, std::vector<Process>& p);
void printTrace(const std::string& title, const std::vector<Process>& p, const Result& r, int last);
void printStats(const std::string& title, const std::vector<Process>& p, const Result& r);
