#ifndef PARSER_H
#define PARSER_H

#define MAX_LEN_OF_NAME_FUNC 150
#define MAX_LEN_OF_NAME_MARK 150
#define MAX_COUNT_OF_MARKS   150

#include <cstdio>
#include "types.h"

int read_com(char *in_com, str_comand *struct_com);
int read_el(char *in_com, int *i, char *adr);
int read_marks (char* txt, buf_of_mark* all_marks, int t_ip);
int while_no_space_read(char* in_com, int* i, char* buf);
int read_ip_if_mark(int ip, buf_of_mark* all_marks, buf_of_code_t buf_of_code);


#endif
