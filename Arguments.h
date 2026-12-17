//
// Created by luca-seltzer on 10/2/26.
//

#ifndef CAP_ARGUMENTS_H
#define CAP_ARGUMENTS_H
#include <vector>
#include <string>
#include <ctype.h>
#include<cstring>

using namespace std;
class Arguments {
public:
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
    vector<char*> args;
};


#endif //CAP_ARGUMENTS_H