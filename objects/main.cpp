#include <stdio.h>
#include <stdlib.h>
#include "../headers/file_proc.h"
#include "../headers/parser.h"
#include "../headers/command.h"
#include "../headers/buffer.h"
#include "../headers/debug.h"

int mark_ip_str_buf_correction(buf_of_code_t* buf_code, buf_of_mark* buf_of_mark, int ip_asm);
void initialize_buffers(buf_of_code_t* buf_code, buf_of_mark* all_marks, FILE* file_l, int hms);
void process_labels(char** txt, buf_of_mark* all_marks, int hms);
void process_commands(char** txt, buf_of_code_t* buf_code, buf_of_mark* all_marks, int hms);
void resolve_jumps(buf_of_code_t* buf_code, buf_of_mark* all_marks);
void cleanup(char** txt, buf_of_code_t* buf_code, buf_of_mark* all_marks, FILE* file, FILE* file_pp);

int main() {
    int hms = 0;

    const char *input_file = "test.txt";
    const char *output_file = "comand_code.txt";
    const char *log_file = "report.txt";

    FILE *file = open_file(input_file, "r");
    FILE *file_pp = open_file(output_file, "w");
    FILE *file_l = open_file(log_file, "w+");

    char **txt = run_write_file(file, &hms);
    printing(hms, txt);

    buf_of_code_t buf_of_code;
    buf_of_mark all_marks;

    initialize_buffers(&buf_of_code, &all_marks, file_l, hms);
    process_labels(txt, &all_marks, hms);
    process_commands(txt, &buf_of_code, &all_marks, hms);
    resolve_jumps(&buf_of_code, &all_marks);
    
    save_int(buf_of_code, file_pp);
    cleanup(txt, &buf_of_code, &all_marks, file, file_pp);

    return 0;
}

void initialize_buffers(buf_of_code_t* buf_code, buf_of_mark* all_marks, FILE* file_l, int hms) {
    buf_code->data = (double*) calloc(hms * 3 + 1, sizeof(double));
    buf_code->count = 0;
    buf_code->count_m = 0;
    buf_code->log = file_l;
    buf_code->buf_of_com_ip.data = (int*) calloc(hms * 3 + 1, sizeof(int));
    buf_code->buf_of_com_ip.count = 0;

    all_marks->data_buf_of_mark = (mark*) calloc(hms + 1, sizeof(mark));
    all_marks->count = 0;
}

void process_labels(char** txt, buf_of_mark* all_marks, int hms) {
    for (int ip_t = 0; ip_t < hms; ip_t++) {
        read_marks(txt[ip_t], all_marks, ip_t);
    }
}

void process_commands(char** txt, buf_of_code_t* buf_code, buf_of_mark* all_marks, int hms) {
    for (int ip = 0; ip < hms; ip++) {
        Command_t command = {.command_code = 0b00000000};
        
        mark_ip_str_buf_correction(buf_code, all_marks, ip);
        read_com(txt[ip], &command.string_command);
        set_code_com(&command, buf_code);
        add_command_in_buf(buf_code, command, *all_marks);
        Dumb(command, *buf_code);
    }
}

void resolve_jumps(buf_of_code_t* buf_code, buf_of_mark* all_marks) {
    for (int j = 0; j < buf_code->buf_of_com_ip.count; j++) {
        if (is_jmp((int)buf_code->data[buf_code->buf_of_com_ip.data[j] - 1]) == 1) {
            for (int i = 0; i < all_marks->count; i++) {
                if (all_marks->data_buf_of_mark[i].ip_str == buf_code->data[buf_code->buf_of_com_ip.data[j]]) {
                    buf_code->data[buf_code->buf_of_com_ip.data[j]] = all_marks->data_buf_of_mark[i].ip_buf;
                }
            }
        }
    }
}

void cleanup(char** txt, buf_of_code_t* buf_code, buf_of_mark* all_marks, FILE* file, FILE* file_pp) {
    fclose(file);
    fclose(file_pp);
    free(txt);
    free(buf_code->data);
    free(buf_code->buf_of_com_ip.data);
    free(all_marks->data_buf_of_mark);
}

int mark_ip_str_buf_correction(buf_of_code_t* buf_code, buf_of_mark* buf_of_mark, int ip_asm) {
    for (int i = 0; i < buf_of_mark->count; i++) {
        if (buf_of_mark->data_buf_of_mark[i].ip_str == ip_asm) {
            buf_of_mark->data_buf_of_mark[i].ip_buf = buf_code->count;
            printf("\nMark named %s ip corrected from %d to %d",
                   buf_of_mark->data_buf_of_mark[i].name, buf_of_mark->data_buf_of_mark[i].ip_str,
                   buf_of_mark->data_buf_of_mark[i].ip_buf);
            fprintf(buf_code->log, "\nMark named %s ip corrected from %d to %d \n",
                    buf_of_mark->data_buf_of_mark[i].name, buf_of_mark->data_buf_of_mark[i].ip_str,
                    buf_of_mark->data_buf_of_mark[i].ip_buf);
        }
    }
    return 0;
}
