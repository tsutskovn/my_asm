#ifndef BUFFER_H
#define BUFFER_H

#include <stdio.h>
#include <string.h>

#include "types.h"

int add_command_in_buf(buf_of_code_t *buf, Command_t command, buf_of_mark all_marks);
void save_int(buf_of_code_t buf_of_code, FILE *file);
int is_jmp(unsigned char code);

#endif
