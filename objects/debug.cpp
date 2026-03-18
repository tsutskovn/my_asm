#include <stdio.h>
#include "../headers/debug.h"

int Dumb(Command_t command, buf_of_code_t buf) {
    fprintf(buf.log,"\n\n------------------------DUMB-----------------------\n");
    fprintf(buf.log,"<%s> <%s> <%s>\n", command.string_command.name, command.string_command.first_arg, command.string_command.sec_arg);
    fprintf(buf.log,"Input command structure:\n");
    fprintf(buf.log,"Command code: %u \n", command.command_code);
    fprintf(buf.log,"Buffer: %d elements. Elements: ", buf.count);

    for (int i = 0; i < buf.count; i++) {
        fprintf(buf.log, "%lf ", buf.data[i]);
    }

    fprintf(buf.log,"\n--------------------END OF DUMB--------------------\n\n");
    return 0;
}
