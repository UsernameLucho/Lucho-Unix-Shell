//
// Created by luca-seltzer on 10/9/26.
//

#ifndef JOBS_H
#define JOBS_H
#include <vector>
using namespace std;
struct job {
    int status;
    int pid;
    char name[100];
};
class JobList {
public:
    vector<job> jobs;
    void AddJob(int pid, char name[100]);
    void RemoveJob(int pid);
    void UpdateJobStatus();
    void PrintJobs();
    void HandleFinishedJobs();
private:
    

};


#endif //JOBS_H
