#ifndef COMMAND_H
#define COMMAND_H

#include "types.h"

COMMAND getCommandName(const char *command_name);
REGISTERS getRegisterName(const char *reg_name);
int set_code_com(Command_t* command, buf_of_code_t* buf_of_code);
int DefineArgType(char *arg, unsigned char *comand_code);
int arg_clear(char* arg);

#endif
