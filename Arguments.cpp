//
// Created by luca-seltzer on 10/2/26.
//

#include "Arguments.h"
using namespace std;
Arguments::Arguments() = default;
Arguments::~Arguments() {
    ClearArgs();
}
char** Arguments::GetArgs() {
    return args.data();
}
char * Arguments::GetArg(int index) {
    return args.at(index);
}
char * Arguments::GetFirstArg() {
    return args.front();
}
char * Arguments::GetLastArg() {
    return args.at(args.size()-2);
}
void Arguments::ParseArgs(char *str) {
    ClearArgs();
    char * tok = strtok(str, " ");
    while(tok != nullptr) {
        char * arg = new char[strlen(tok)+1];
        strcpy(arg, tok);
        args.push_back(arg);
        tok = strtok(nullptr, " ");
    }
    args.push_back(nullptr);
}

void Arguments::ClearArgs() {
    for (char * arg : args) {
        delete[] arg;
    }
    args.clear();
}

void Arguments::PopArg() {
    delete[] args[args.size()-2];
    args.erase(args.end()-2);
}
