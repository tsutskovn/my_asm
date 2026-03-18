#include <string.h>
#include "../headers/parser.h"

int read_com(char* in_com, str_comand* struct_com)
{
    int i = 0;
    
    read_el(in_com, &i, struct_com->name);
    read_el(in_com, &i, struct_com->first_arg);
    read_el(in_com, &i, struct_com->sec_arg);

    return 0;
}


int read_el(char* in_com, int* i, char* adr)
{
    char buf[MAX_LEN_OF_NAME_FUNC] = {0};

    while_no_space_read(in_com, i, buf);
    strcpy(adr, buf);

    return 0;
}

int while_no_space_read(char* in_com, int* i, char* buf)
{

    int ip_buf = 0;
    char ch = in_com[*i];

    if (ch == '\0' || ch == EOF) return 1;           

    while (ch != '\0' && ch != EOF && ch != ' ')
    {
        buf[ip_buf] = ch;
        ip_buf += 1;

        (*i) += 1;
        ch = in_com[*i];

        if (ch == '\0' || ch == EOF) return 1;
    }
    
    (*i) += 1;
    return 0;
}

int read_marks (char* txt, buf_of_mark* all_marks, int t_ip)
{
    char buf[MAX_LEN_OF_NAME_MARK] = {};
    
    for (int i = 0; txt[i] != '\0'; i++)
    {
        if (txt[i] == ':')
        {
            strncpy((all_marks->data_buf_of_mark)[all_marks->count].name, buf, i);
            (all_marks->data_buf_of_mark)[all_marks->count].ip_str = t_ip;
            all_marks->count += 1;
            txt = 0;
            return 0;
        }

        buf[i] = txt[i];
    }

    return 1;
}
