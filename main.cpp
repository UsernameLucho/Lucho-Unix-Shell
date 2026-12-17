#include <cstring>
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string>
#include "Arguments.h"
#include  "Jobs.h"
#define SIZE 1024
extern char **environ;		/* environment info */
using namespace std;
int main(int argc, char **argv){
    //int size;
    //char *argvNew[5];
    Arguments args;
    Jobs jobs;
    int pid;
    char input[SIZE];
    for (int i = 0; i < SIZE; i++) {
        input[i] = '\0';
    }
    while (jobs.HandleFinishedJobs(),cout<<"==> ",(cin.getline(input, SIZE) && strcmp(input, "exit") != 0)) {
        int end = sizeof(input) - 1;
        input[end] = '\0';
        args.ParseArgs(input);

        if(strcmp(args.GetLastArg(), "&") == 0) {
            args.PopArg();
            //cout<<args.GetLastArg()<<endl;
            if ((pid = fork()) < 0) {
                cerr << "Fork error\n";
                exit(1);
            }
            else if (pid == 0) {

                if (execvp(args.GetFirstArg(), args.GetArgs()) < 0) {
                    cerr << "Execve error\n";
                    exit(1);
                }
            }
            else {
                jobs.AddJob(pid, args.GetFirstArg());

            }
        }
        else if (strcmp(input, "jobs") == 0) {
            jobs.PrintJobs();
        }
        else if (strcmp(args.GetFirstArg(), "cd") == 0) {
            char s[100];
            chdir(args.GetLastArg());
            printf("%s\n", getcwd(s, 100));
        }
        else {
            if ((pid = fork()) < 0) {
                cerr << "Fork error\n";
                exit(1);
            }
            else if (pid == 0) {
                /* child process */
                if (execvp(args.GetFirstArg(), args.GetArgs()) < 0) {
                    cerr << "Execve error\n";
                    exit(1);
                }
            }
            else {
                /* parent */
                waitpid(pid, 0, 0);		/* wait for the child to finish */
            }

       }

        //args.ClearArgs();
    }


}
