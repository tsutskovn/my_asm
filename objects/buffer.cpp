#include <stdlib.h>
#include "../headers/buffer.h"
#include "../headers/command.h"
#include <stdio.h>

int add_command_in_buf(buf_of_code_t *buf, Command_t command, buf_of_mark all_marks) {
    if (command.command_code == 0) {
        return 1;
    }

    buf->data[buf->count++] = command.command_code;
    buf->buf_of_com_ip.data[buf->buf_of_com_ip.count] = buf->count;
    buf->buf_of_com_ip.count ++;

    if ((command.command_code & REGISTER) == REGISTER) {
        buf->data[buf->count++] = getRegisterName(command.string_command.first_arg);

        if ((command.command_code & IMMEDIATE) == IMMEDIATE) {
            isdigit()
            buf->data[buf->count++] = atoi(command.string_command.sec_arg);
        }
    } 
    
    else if ((command.command_code & IMMEDIATE) == IMMEDIATE) {
        buf->data[buf->count++] = atof(command.string_command.first_arg);
    }

    else if (is_jmp(command.command_code) == 1) {
        for (int i = 0; i < all_marks.count; i++){
           if (strcmp((all_marks.data_buf_of_mark)[i].name, command.string_command.first_arg) == 0)
            buf->data[buf->count++] = (all_marks.data_buf_of_mark)[i].ip_str;
            
        }
    }
    
    return 0;
}

int is_jmp(unsigned char code) {
    if ((int)(code & 0b00011111) < 20 && (int)(code & 0b00011111) > 11) return 1;
    return 0;
}
void save_int(struct buf_of_code_t buf_of_code, FILE *file) {
    fprintf(file, "%d ", buf_of_code.count);

    for (int i = 0; i < buf_of_code.count; i++) {
        fprintf(file, "%lf ", buf_of_code.data[i]);
    }
}
