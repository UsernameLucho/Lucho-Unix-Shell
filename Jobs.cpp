//
// Created by luca-seltzer on 10/9/26.
//

#include "Jobs.h"

#include <cstring>
#include <iostream>
#include <ostream>
#include <sys/wait.h>

void JobList::AddJob(int pid, char name[100]) {
    struct job j = {0};
    j.pid = pid;
    strcpy(j.name, name);
    jobs.push_back(j);
}
void JobList::PrintJobs() {
    for (const auto& j : jobs) {
        cout << j.pid << " " << j.name << endl;
    }
}

void JobList::HandleFinishedJobs() {
    UpdateJobStatus();
    for (auto it = jobs.begin(); it != jobs.end(); ) {
        if (it->status == 1) {
            cout << "[done] " << it->pid << " " << it->name << endl;
            it = jobs.erase(it);
        } else {
            ++it;
        }
    }
}
void JobList::UpdateJobStatus() {
    for (auto it = jobs.begin(); it != jobs.end(); ++it) {
        if (waitpid(it->pid, nullptr, WNOHANG) != 0) {
            it->status = 1;
        }
    }
}