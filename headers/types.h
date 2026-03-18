#pragma once

#include "../../CPU_@/cpu.h" 

#define MAX_LEN_OF_NAME_FUNC 150
#define MAX_LEN_OF_NAME_MARK 150
#define MAX_COUNT_OF_MARKS   150
#define MAX_COUNT_OF_COMAND  150
#define SIZE_OF_RAM          1000

struct str_comand {
    char name[MAX_LEN_OF_NAME_FUNC];
    char first_arg[MAX_LEN_OF_NAME_FUNC];
    char sec_arg[MAX_LEN_OF_NAME_FUNC];
};

struct str_command_v2 {
    char name[MAX_LEN_OF_NAME_FUNC];
    double first_arg;
    double sec_arg;
};


struct mark {
    char name[MAX_LEN_OF_NAME_MARK];
    int ip_str;
    int ip_buf;
};

struct buf_of_mark {
    mark* data_buf_of_mark;
    int count;
};

struct buf_of_com_ip_t {
    int* data;
    int count;
};

struct buf_of_code_t {
    double* data;
    int count;
    int count_m;
    FILE* log;
    buf_of_com_ip_t buf_of_com_ip;
};

enum COMMAND {
    UNKNOWN_C,
    PUSH,
    POP,
    ADD,
    SUB,
    MUL,
    DIV,
    SQR,
    SQRT,
    OUT,
    INRAM,
    INCIRC,
    JMP,
    JAE,
    JA,
    JB,
    JBE,
    JE,
    JNE,
    CALL,
    RET,
    HALT,
    ZEL,
    MEOW,
    IN
};

enum REGISTERS {
    UNKNOWN_R,
    Ax,
    Bx,
    Cx,
    Dx
};

enum ARG_TYPE_T {
    EMPTY     = 0,
    IMMEDIATE = 32,
    REGISTER  = 64,
    MEMORY    = 128
};

struct CommandNameStruct {
    COMMAND     enum_command;
    const char* str_name_command;
    int (*execute)(CPU *cpu);
};

struct RegNameStruct {
    REGISTERS   enum_reg;
    const char* arg_name_reg;
};

#define HOW_MANY_COMMAND 24

const CommandNameStruct array_names_com[HOW_MANY_COMMAND] = {
    {PUSH,  "PUSH",  executePush},
    {POP,   "POP",   executePop },
    {ADD,   "ADD",   executeAdd },
    {SUB,   "SUB",   executeSub },
    {MUL,   "MUL",   executeMul },
    {DIV,   "DIV",   executeDiv },
    {SQR,   "SQR",   executeSqr },
    {SQRT,  "SQRT",  executeSqrt},
    {OUT,   "OUT",   executeOut },
    {CALL,  "CALL",  executeCALL },
    {RET,   "RET",   executeRET },
    {INRAM, "INRAM", executeINRAM}, 
    {INCIRC,"INCIRC",executeINCIRC}, 
    {JMP,   "JMP",   executeJump},
    {JAE,   "JAE",   executeJAE },
    {JA,    "JA",    executeJA  },
    {JB,    "JB",    executeJB  },
    {JBE,   "JBE",   executeJBE },
    {JE,    "JE",    executeJE  },
    {JNE,   "JNE",   executeJNE },
    {HALT,  "HALT",  executeHalt},
    {ZEL,  "ZEL",    executeZEL},
    {MEOW,  "MEOW",  executeMEOW},
    {IN,  "IN",       executeIN}
};

#define HOW_MANY_REGISTERS 4
const RegNameStruct array_names_registers[HOW_MANY_REGISTERS] = {
    {Ax,  "Ax" },
    {Bx,  "Bx" },
    {Cx,  "Cx" },
    {Dx,  "Dx" }
};

struct Command_t {
    str_comand string_command;
    unsigned char command_code;
};
