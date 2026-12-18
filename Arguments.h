//
// Created by luca-seltzer on 10/2/26.
//

#ifndef ARGUMENTS_H
#define ARGUMENTS_H
#include <vector>
#include <string>
#include <ctype.h>
#include<cstring>

using namespace std;
class Arguments {
public:
    vector<char*> args;
    Arguments();
    ~Arguments();
    char ** GetArgs();
    char * GetArg(int index);
    char * GetFirstArg();
    char * GetLastArg();
    void PopArg();
    void ParseArgs(char * str);
    void ClearArgs();
private:
    
};


#endif //ARGUMENTS_H