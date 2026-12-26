#include <stdint.h>
#include <stdio.h>
#define CKEYBOARD_IMPLEMENTATION
#include "../../src/ckeyboard.h"

int main(void)
{
    int res = Ckey_Error_None;

    uint32_t expected = 0x00010000;
    uint32_t version = ckey_version();

    if ( version != expected )
    {
        fprintf(stderr, "version check error. Given: %#x, expected: %#x\n",
                version, expected);
        return 1;
    }

    return res;
}
