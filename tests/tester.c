#include <stdio.h>
#include <string.h>

#ifndef BUILD_DIR
#define BUILD_DIR "build"
#endif /* ifndef BUILD_DIR */

#define NOB_IMPLEMENTATION
#include "nob.h"

static bool build_test(const char* test_path);
static bool run_test(const char* test_path);
static bool clear_dir(Walk_Entry walk_entry);

int main(int argc, char *argv[])
{
    GO_REBUILD_URSELF(argc, argv);

    set_log_handler(cancer_log_handler);

    if ( argc > 1 )
    {
        if ( !strcmp(argv[1],"-h") )
        {
            printf(
                    "tester usage: ./tester <-h/-c> <test name>...\n"
                    "\n"
                    "\t\t-c\t\tclean test dir\n"
                    "\t\t-h\t\tPrints this help\n"
                    "\n"
                    "If not <test name> is given all the tests will be executed\n"
                  );
        }
        else if ( !strcmp(argv[1],"-c") )
        {
            const char* nob = argv[0];
            const char* nob_old = temp_sprintf("%s.old", nob);

            if ( file_exists( BUILD_DIR ) ) walk_dir(BUILD_DIR, clear_dir, .post_order = true);
            if ( file_exists( nob_old ) ) delete_file(nob_old);
            if ( file_exists( nob ) ) delete_file(nob);
        }

        return 0;
    }

    if ( !file_exists(BUILD_DIR) ) mkdir_if_not_exists(BUILD_DIR);

    if ( argc <= 1 ) //no argument passed. Do all of them
    {
        Dir_Entry dir = {0};

        if( !dir_entry_open(".", &dir) )
        {
            return 1;
        }

        while( dir_entry_next(&dir) )
        {
            File_Type f_type = get_file_type(dir.name);
            if (
                    !strcmp(dir.name, ".") ||
                    !strcmp(dir.name, "..") ||
                    !strcmp(dir.name, BUILD_DIR) ||
                    f_type != FILE_DIRECTORY )
            {
                continue;
            }

            if ( !build_test(dir.name) )
            {
                nob_log(WARNING, "invalid test: %s. Skipping\n", dir.name);
                continue;
            }

            if ( !run_test(dir.name) )
            {
                nob_log(WARNING, "test failed: %s. \n", dir.name);
            }
        }

        dir_entry_close(dir);
    }
    else
    {
        for ( int i=1; i<argc; i++)
        {
            const char* test_path = argv[1];

            if ( !build_test(test_path) )
            {
                nob_log(WARNING, "invalid test: %s. Skipping\n", test_path);
                continue;
            }

            if ( !run_test(test_path) )
            {
                nob_log(WARNING, "test failed: %s\n", test_path);
            }
        }
    }


    return 0;
}

static bool build_test(const char* test_path)
{
    bool res = false;
    Cmd cmd = {0};

    if ( !file_exists(test_path) || get_file_type(test_path) != FILE_DIRECTORY )
    {
        nob_log(WARNING, "invalid test: %s. Skipping\n", test_path);
        return false;
    }

    nob_cc(&cmd);
    nob_cc_flags(&cmd);
    cmd_append(&cmd,"-Wconversion");
    cmd_append(&cmd,"-std=c99");
    cmd_append(&cmd, temp_sprintf("%s/main.c", test_path));
    cmd_append(&cmd,"-o");
    cmd_append(&cmd, temp_sprintf("%s/%s", BUILD_DIR, test_path));

    res = cmd_run(&cmd);

    cmd_free(cmd);
    return res;
}

static bool run_test(const char* test_path)
{
    bool res = false;
    Cmd cmd = {0};
    const char* full_path = temp_sprintf("%s/%s", BUILD_DIR, test_path);

    if ( !file_exists(full_path) || get_file_type(full_path) != FILE_REGULAR )
    {
        return false;
    }

    cmd_append(&cmd, full_path);

    res = cmd_run(&cmd);

    cmd_free(cmd);
    return res;
}

static bool clear_dir(Walk_Entry walk_entry)
{
    return delete_file(walk_entry.path);
}
