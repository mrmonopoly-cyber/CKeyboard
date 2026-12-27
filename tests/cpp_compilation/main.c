#define _POSIX_C_SOURCE 230809L
#define _DEFAULT_SOURCE

#include <stdint.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wsign-conversion"
#pragma GCC diagnostic ignored "-Wpedantic"
#define NOB_NO_ECHO
#define NOB_IMPLEMENTATION
#include "nob.h"
#pragma GCC diagnostic pop

#define TEMP_FILE_CMP "temp_c.cpp"
#define TEMP_FILE_SRC "ckeyboard"

static const char to_compile[] =
{
#embed "./dummy.cpp"
};

static const char ckey_src[] =
{
#embed "../../src/ckeyboard.h"
};

static bool test_with_compiler(const char* compiler);

int main(void)
{
    if ( !write_entire_file(TEMP_FILE_CMP, to_compile, sizeof(to_compile)) )
    {
        nob_log(ERROR, "Failed to generate temp file for test");
        return -99;
    }

    if ( !write_entire_file(TEMP_FILE_SRC".h", ckey_src, sizeof(ckey_src)) )
    {
        nob_log(ERROR, "Failed to generate temp file for test");
        return -99;
    }

    if ( !write_entire_file(TEMP_FILE_SRC".c", ckey_src, sizeof(ckey_src)) )
    {
        nob_log(ERROR, "Failed to generate temp file for test");
        return -99;
    }

    if ( !test_with_compiler("g++") ) return 1;
    if ( !test_with_compiler("clang++") ) return 1;

    return 0;
}

static bool test_with_compiler(const char* compiler)
{
    bool res = false;
    Cmd cmd = {0};

    nob_cc(&cmd);
    cmd_append(&cmd, "-Wall");
    cmd_append(&cmd, "-Wextra");
    cmd_append(&cmd, "-Wconversion");
    cmd_append(&cmd, "-Wno-pragma-once-outside-header");
    cmd_append(&cmd, "-Werror");
    cmd_append(&cmd, "-pedantic");
    cmd_append(&cmd, "-fsanitize=address,undefined");
    cmd_append(&cmd, "--std=c99");

    cmd_append(&cmd, TEMP_FILE_SRC".c");

    cmd_append(&cmd, "-c");

    res = cmd_run(&cmd, 0);

    cmd_append(&cmd, compiler);
    cmd_append(&cmd, "-Wall");
    cmd_append(&cmd, "-Wextra");
    cmd_append(&cmd, "-Wconversion");
    cmd_append(&cmd, "-Werror");
    cmd_append(&cmd, "-pedantic");
    cmd_append(&cmd, "-fsanitize=address,undefined");
    cmd_append(&cmd, "--std=c++23");

    cmd_append(&cmd, "-o", "main");

    cmd_append(&cmd, TEMP_FILE_SRC".o");
    cmd_append(&cmd, TEMP_FILE_CMP);


    res = cmd_run(&cmd, 0);


    cmd_free(cmd);

    return res;
}
