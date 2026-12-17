//
// Created by luca-seltzer on 10/9/26.
//

#ifndef CAP_JOBS_H
#define CAP_JOBS_H
#include <vector>
using namespace std;
struct job {
    int status;
    int pid;
    char name[100];
};
class Jobs {
public:
    void AddJob(int pid, char name[100]);
    void RemoveJob(int pid);
    void UpdateJobStatus();
    void PrintJobs();
    void HandleFinishedJobs();
private:
    vector<job> jobs;

};


#endif //CAP_JOBS_H
