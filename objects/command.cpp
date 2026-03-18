#include <string.h>
#include <ctype.h>
#include <stdio.h>

#include "../headers/command.h"

COMMAND getCommandName(const char *command_name) {
    for (int i = 0; i < HOW_MANY_COMMAND; i++) {
        if (strcmp(command_name, array_names_com[i].str_name_command) == 0) 
        return array_names_com[i].enum_command;
    }
    
    return UNKNOWN_C;
}

REGISTERS getRegisterName(const char *reg_name) {
    for (int i = 0; i < HOW_MANY_REGISTERS; i++) {
        if (strcmp(reg_name, array_names_registers[i].arg_name_reg) == 0) 
        return array_names_registers[i].enum_reg;
    }

    return UNKNOWN_R;
}


int set_code_com(Command_t* command, buf_of_code_t* buf_of_code) {
    COMMAND num_of_comand = getCommandName(command->string_command.name);

    for (int i = 0; i < HOW_MANY_COMMAND; i++) {
        if (num_of_comand == array_names_com[i].enum_command) {
            command->command_code |= array_names_com[i].enum_command;
        }
    }

    DefineArgType(command->string_command.first_arg, &command->command_code);
    DefineArgType(command->string_command.sec_arg, &command->command_code);

    return 0;
}

int DefineArgType(char *arg, unsigned char *comand_code) {    
    if (arg[0] == '[')  *comand_code |= MEMORY;

    arg_clear (arg);
    
    if (isdigit(arg[0]) != 0 || isdigit(arg[1]) != 0) *comand_code |= IMMEDIATE;
    
    if (getRegisterName(arg) != UNKNOWN_R) {
        *comand_code |= REGISTER;
    }

    else *comand_code |= EMPTY;

    return 0;
}

int arg_clear(char* arg) {
    int i = 0;
    int j = 0;

    while (arg[i] != '\0') {
        if (arg[i] != '[' && arg[i] != ']') arg[j++] = arg[i];

        i++;
    }

    arg[j] = '\0'; 
    return 0;
}
