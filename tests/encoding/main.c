#include <stdio.h>
#define CKEYBOARD_IMPLEMENTATION
#include "../../src/ckeyboard.h"

static Ckey_Error encode_number(const Ckey_Number num);
static Ckey_Error encode_ulalph(const bool uppercase, const char ulalph);

int main(void)
{
    int res = Ckey_Error_None;

    for ( Ckey_Number n=Ckey_Number_0; n<Ckey_Number_Count; n++ )
    {
        if ( (res = encode_number(n)) != Ckey_Error_None )
        {
            return res;
        }
    }

    for ( char lc='a'; lc<'z'; lc++ )
    {
        if ( (res = encode_ulalph(false, lc)) != Ckey_Error_None )
        {
            return res;
        }
    }

    for ( char uc='A'; uc<'Z'; uc++ )
    {
        if ( (res = encode_ulalph(true, uc)) != Ckey_Error_None )
        {
            return res;
        }
    }

    return res;
}

static Ckey_Error encode_ulalph(const bool uppercase, const char ulalph)
{
    Ckey_Error res = Ckey_Error_None;

    CKey_UserReqEncoded expected = ((CKey_UserReqEncoded) ulalph << 8u) | (!uppercase <<  4) ;
    CKey_UserReqEncoded o_encoded = {0};
    CKey_UserReq ureq = {
        .action = Ckey_Action_Press,
        .type = uppercase ? Ckey_Button_Ualphabet : Ckey_Button_Lalphabet,
        .value.v_l_u_alph = ulalph,
    };

    if ( (res = ckey_encode(&o_encoded, &ureq)) != Ckey_Error_None )
    {
        return res;
    }

    if ( o_encoded != expected )
    {
        fprintf(stderr, "error encoding %s charachter %c. Expected: %#x, given: %#x\n",
                uppercase ? "upper" : "lower", ulalph, expected, o_encoded);
        res = Ckey_Error_Count;
    }


    return res;
}

static Ckey_Error encode_number(const Ckey_Number num)
{
    Ckey_Error res = Ckey_Error_None;

    CKey_UserReqEncoded expected = ((CKey_UserReqEncoded) num << 8u) | 0x0020 ;
    CKey_UserReqEncoded o_encoded = {0};
    CKey_UserReq ureq = {
        .action = Ckey_Action_Press,
        .type = Ckey_Button_Numeric,
        .value.v_num = num,
    };

    if ( (res = ckey_encode(&o_encoded, &ureq)) != Ckey_Error_None )
    {
        return res;
    }

    if ( o_encoded != expected )
    {
        fprintf(stderr, "error encoding number. Expected: %#x, given: %#x\n", expected, o_encoded);
        res = Ckey_Error_Count;
    }


    return res;
}
