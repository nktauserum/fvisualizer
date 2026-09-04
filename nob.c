#define NOB_IMPLEMENTATION
#include "nob.h"

Cmd cmd = {0};

int main(int argc, char **argv)
{
    cmd_append(&cmd, "cc");
    cmd_append(&cmd, "-Wall");
    cmd_append(&cmd, "-Wextra");
    cmd_append(&cmd, "-ggdb");
    // cmd_append(&cmd, "-I/usr/local/include");
    // cmd_append(&cmd, "-o", "./main", "main.c");
    // cmd_append(&cmd, "-L/usr/local/lib/");
    // cmd_append(&cmd, "-l:libraylib.a");
    // cmd_append(&cmd, "-lm");
    // cmd_append(&cmd, "-lX11");
    //
    cmd_append(&cmd, "-o", "parse", "parse.c");
    if (!cmd_run(&cmd)) return 1;

    return 0;
}
