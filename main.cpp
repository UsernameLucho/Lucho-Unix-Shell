#include <cstring>
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string>
#include <fcntl.h>
#include "Arguments.h"
#include  "Jobs.h"
#define SIZE 1024
extern char **environ;		/* environment info */
using namespace std;
int checkArgs(vector<char*> args, char * target){
    int position = 0;
    for (char * arg : args) {
        if (arg == nullptr) break;
        if(strcmp(arg, target) == 0){
            return position;
        }
        position ++;
    }
    return -1;
}
int main(int argc, char **argv){
    //int size;
    //char *argvNew[5];
    int match;
    Arguments args;
    JobList jobs;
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
        else if ((match = checkArgs(args.args, "|")) > -1){
            int fd[2];
            if (pipe(fd) == -1) {
                perror("pipe");
                return 1;
            }
            //fork 1 for ouptut
            if ((pid = fork()) < 0) {
                cerr << "Fork error\n";
                exit(1);
            }
            
            else if (pid == 0) {
                close(fd[0]);
                if (dup2(fd[1], STDOUT_FILENO) == -1) {
                    perror("dup2");
                    exit(1);
                }
                close(fd[1]);
                args.args[match] = nullptr;
            
                /* child process */
                if (execvp(args.GetFirstArg(), args.GetArgs()) < 0) {
                    cerr << "Execve error\n";
                    exit(1);
                }   
            }
            //fork 2 for input
            if ((pid = fork()) < 0) {
                cerr << "Fork error\n";
                exit(1);
            }
            else if (pid == 0) {
                close(fd[1]);
                if (dup2(fd[0], STDIN_FILENO) == -1) {
                    perror("dup2");
                    exit(1);
                }
                close(fd[0]);
                args.args[match] = nullptr;
                  /* child process */
                if (execvp(args.args[match+1], args.GetArgs() + match + 1) < 0) {
                    cerr << "Execve error\n";
                    exit(1);
                }   

            }
            else {
                close(fd[0]);
                close(fd[1]);
                /* parent */
                waitpid(pid, 0, 0);		/* wait for the child to finish */
                
            }
            
        }
        else {
            if ((pid = fork()) < 0) {
                cerr << "Fork error\n";
                exit(1);
            }
            else if (pid == 0) {
                // check redirect
                if((match = checkArgs(args.args, "<")) > -1){
                    int fd = open(args.GetArg(match + 1), O_RDONLY);
                    if(fd<0){perror("open"); exit(1);}
                    if (dup2(fd, STDIN_FILENO) == -1) {
                        perror("dup2");
                        exit(1);
                    }
                    close(fd);
                    args.args[match] = nullptr;
                }
                //check other way
                else if((match = checkArgs(args.args, ">")) > -1){
                    int fd = open(args.GetArg(match + 1), O_WRONLY | O_CREAT| O_TRUNC, 0644);
                    if(fd<0){perror("open"); exit(1);}
                    if (dup2(fd, STDOUT_FILENO) == -1) {
                        perror("dup2");
                        exit(1);
                    }
                    close(fd);
                    args.args[match] = nullptr;
                }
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
