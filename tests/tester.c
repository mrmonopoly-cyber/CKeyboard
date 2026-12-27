#define _POSIX_C_SOURCE 200809L
#define _DEFAULT_SOURCE


#include <stdint.h>
#include <stdio.h>
#include <string.h>

#ifndef BUILD_DIR
#define BUILD_DIR "build"
#endif /* ifndef BUILD_DIR */

#define NOB_NO_ECHO
#define NOB_IMPLEMENTATION
#include "nob.h"

static bool build_test(const char* test_path);
static bool run_test(const char* test_path);
static bool clear_dir(Walk_Entry walk_entry);
#define RUN_TEST(PATH, PASSED, FAILED)                                                          \
    do                                                                                          \
    {                                                                                           \
        const char* __full_path = (PATH);                                                       \
        if ( !run_test(__full_path) )                                                           \
        {                                                                                       \
            (*(FAILED))++;                                                                      \
            nob_log(WARNING, "test failed: %s.", __full_path);                                  \
        }else                                                                                   \
        {                                                                                       \
            (*(PASSED))++;                                                                      \
            nob_log(INFO, "test passed: %s.", __full_path);                                     \
        }                                                                                       \
    } while(0)

int main(int argc, char *argv[])
{
    uint32_t passed = 0;
    uint32_t failed = 0;
    GO_REBUILD_URSELF(argc, argv);

    set_log_handler(cancer_log_handler);

    if ( !file_exists(BUILD_DIR) ) mkdir_if_not_exists(BUILD_DIR);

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
        else
        {
            for ( int i=1; i<argc; i++)
            {
                const char* test_path = argv[i];

                if ( !build_test(test_path) )
                {
                    nob_log(WARNING, "invalid test: %s. Skipping\n", test_path);
                    continue;
                }

                RUN_TEST(test_path, &passed, &failed);
            }
        }
    }
    else //no argument passed. Do all of them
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

            RUN_TEST(dir.name, &passed, &failed);
        }

        dir_entry_close(dir);
    }

    nob_log(INFO, "test results: Passed: %d\t Failed: %d", passed, failed);


    return (int) failed;
}

static bool build_test(const char* test_path)
{
    bool res = false;
    Cmd cmd = {0};
    const char* test_dir = temp_sprintf("%s/%s", BUILD_DIR, test_path);

    if ( !file_exists(test_path) || get_file_type(test_path) != FILE_DIRECTORY )
    {
        nob_log(WARNING, "invalid test: %s. Skipping\n", test_path);
        goto end;
    }

    if ( !file_exists(test_dir) ) mkdir_if_not_exists(test_dir);


    nob_cc(&cmd);
    cmd_append(&cmd,"-Wall");
    cmd_append(&cmd,"-Wextra");
    cmd_append(&cmd,"-Wconversion");
    cmd_append(&cmd,"-Werror");
    cmd_append(&cmd,"-pedantic");
    cmd_append(&cmd,"-std=c23");
    cmd_append(&cmd,"-fsanitize=address,undefined");
    cmd_append(&cmd, temp_sprintf("%s/main.c", test_path));
    cmd_append(&cmd,"-o");
    cmd_append(&cmd, temp_sprintf("%s/%s/%s", BUILD_DIR, test_path, test_path));

    res = cmd_run(&cmd, 0);

end:
    cmd_free(cmd);
    return res;
}

static bool run_test(const char* test_path)
{
    bool res = false;
    Cmd cmd = {0};
    const char* pwd = get_current_dir_temp();
    const char* test_dir = temp_sprintf("%s/%s", BUILD_DIR, test_path);

    if ( !file_exists(test_dir) )
    {
        nob_log(ERROR, "test %s does not exists", test_path);
    }

    set_current_dir(test_dir);

    if ( !file_exists(test_path) || get_file_type(test_path) != FILE_REGULAR )
    {
        nob_log(ERROR, "invalid test: %s", test_path);
        goto end;
    }

    cmd_append(&cmd, temp_sprintf("./%s", test_path));

    res = cmd_run(&cmd, 0);

end:
    cmd_free(cmd);
    set_current_dir(pwd);
    return res;
}

static bool clear_dir(Walk_Entry walk_entry)
{
    return delete_file(walk_entry.path);
}
