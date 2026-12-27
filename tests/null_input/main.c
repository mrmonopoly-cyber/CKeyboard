#include <stdio.h>

#define CKEYBOARD_IMPLEMENTATION
#include "../../src/ckeyboard.h"

#define CHECK_INPUT(OP, ENCODE, REQ)                                                            \
do                                                                                              \
{                                                                                               \
    if ( (res = ckey_##OP((ENCODE), (REQ))) != Ckey_Error_InvalidInput )                        \
    {                                                                                           \
        fprintf(stderr, "ckey_"#OP "(" #ENCODE"," #REQ ") not recognized\n");                   \
        res = Ckey_Error_Count;                                                                 \
        goto end;                                                                               \
    }                                                                                           \
}while(0)                                                                                       \

int main(void)
{
    Ckey_Error res = Ckey_Error_None;
    CKey_UserReqEncoded encoded = { .data = { 0x12, 0x34 } };
    CKey_UserReq req = {0};

    CHECK_INPUT(encode, nullptr, nullptr);
    CHECK_INPUT(encode, &encoded, nullptr);
    CHECK_INPUT(encode, nullptr, &req);

    CHECK_INPUT(decode, encoded, nullptr);

    res = Ckey_Error_None;
end:
    return (int) res;
}
