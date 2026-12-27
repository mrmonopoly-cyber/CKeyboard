#include <stdio.h>
#include <string.h>
#define CKEYBOARD_IMPLEMENTATION
#include "../../src/ckeyboard.h"

static Ckey_Error encode_number(const Ckey_Number num);
static Ckey_Error encode_ulalph(const bool uppercase, const char ulalph);
static Ckey_Error check_decode(const CKey_UserReq expected, const CKey_UserReqEncoded encoded);
static Ckey_Error encode_special(const Ckey_Special spec);

int main(void)
{
    int res = Ckey_Error_None;

    for ( Ckey_Number n=Ckey_Number_0; n<Ckey_Number_Count; n++ )
    {
        if ( (res = (int) encode_number(n)) != Ckey_Error_None )
        {
            return res;
        }
    }

    for ( Ckey_Special spec=0; spec<Ckey_Special_Count; spec++ )
    {
        if ( (res = (int) encode_special(spec)) != Ckey_Error_None )
        {
            return res;
        }
    }

    for ( char lc='a'; lc<'z'; lc++ )
    {
        if ( (res = (int) encode_ulalph(false, lc)) != Ckey_Error_None )
        {
            return res;
        }
    }

    for ( char uc='A'; uc<'Z'; uc++ )
    {
        if ( (res = (int) encode_ulalph(true, uc)) != Ckey_Error_None )
        {
            return res;
        }
    }

    return res;
}

static Ckey_Error encode_ulalph(const bool uppercase, const char ulalph)
{
    Ckey_Error res = Ckey_Error_None;

    CKey_UserReqEncoded expected = { .data = { (uint8_t) (!uppercase <<  4), (uint8_t) ulalph } };
    CKey_UserReqEncoded o_encoded = {0};
    CKey_UserReq ureq = {
        .action = Ckey_Action_Press,
        .type = uppercase ? Ckey_Button_Ualphabet : Ckey_Button_Lalphabet,
        .value.v_l_u_alph = (CKey_Value) ulalph,
    };

    if ( (res = ckey_encode(&o_encoded, &ureq)) != Ckey_Error_None )
    {
        goto end;
    }


    if ( memcmp(&o_encoded, &expected, sizeof(expected)) )
    {
        fprintf(stderr, "error encoding %s charachter %c. Expected: %#x,%#x , given: %#x, %#x\n",
                uppercase ? "upper" : "lower", ulalph,
                expected.data[0], expected.data[1],
                o_encoded.data[0], o_encoded.data[1]
                );
        res = Ckey_Error_Count;
        goto end;
    }

    if ( (res = check_decode(ureq, o_encoded)) != Ckey_Error_None )
    {
        fprintf(stderr, "failed to decode: %c\n", ulalph);
        goto end;
    }

end:
    return res;
}

static Ckey_Error encode_number(const Ckey_Number num)
{
    Ckey_Error res = Ckey_Error_None;

    CKey_UserReqEncoded expected = { .data = { 0x20, (uint8_t) num, } };
    CKey_UserReqEncoded o_encoded = {0};
    CKey_UserReq ureq = {
        .action = Ckey_Action_Press,
        .type = Ckey_Button_Numeric,
        .value.v_num = num,
    };

    if ( (res = ckey_encode(&o_encoded, &ureq)) != Ckey_Error_None )
    {
        goto end;
    }

    if ( memcmp(&o_encoded, &expected, sizeof(expected)) )
    {
        fprintf(stderr, "error encoding number: %d. Expected: %#x, %#x, given: %#x, %#x\n",
                num,
                expected.data[0], expected.data[1],
                o_encoded.data[0], o_encoded.data[1]
                );
        res = Ckey_Error_Count;
        goto end;
    }

    if ( (res = check_decode(ureq, o_encoded)) != Ckey_Error_None )
    {
        fprintf(stderr, "failed to decode: %d\n", num);
        goto end;
    }

end:
    return res;
}

static Ckey_Error encode_special(const Ckey_Special spec)
{
    Ckey_Error res = Ckey_Error_None;

    CKey_UserReqEncoded expected = { .data = { 0x30, (uint8_t) spec, } };
    CKey_UserReqEncoded o_encoded = {0};
    CKey_UserReq ureq = {
        .action = Ckey_Action_Press,
        .type = Ckey_Button_Special,
        .value.v_special = spec,
    };

    if ( (res = ckey_encode(&o_encoded, &ureq)) != Ckey_Error_None )
    {
        goto end;
    }

    if ( memcmp(&o_encoded, &expected, sizeof(expected)) )
    {
        fprintf(stderr, "error encoding special: %d. Expected: %#x, %#x, given: %#x, %#x\n",
                spec,
                expected.data[0], expected.data[1],
                o_encoded.data[0], o_encoded.data[1]
                );
        res = Ckey_Error_Count;
        goto end;
    }

    if ( (res = check_decode(ureq, o_encoded)) != Ckey_Error_None )
    {
        fprintf(stderr, "failed to decode: %d\n", spec);
        goto end;
    }

end:
    return res;
}

static Ckey_Error check_decode(const CKey_UserReq expected, const CKey_UserReqEncoded encoded)
{
    Ckey_Error res = Ckey_Error_None;
    CKey_UserReq o_decoded = {0};

    if ( (res = ckey_decode(encoded, &o_decoded)) != Ckey_Error_None )
    {
        goto end;
    }

    if ( memcmp(&o_decoded, &expected, sizeof(expected)) )
    {
        fprintf(stderr,
                "error decoding. "
                "Expected: action: %d, type: %d, value: %d, "
                "given: action: %d, type: %d, value: %d"
                "\n",
                expected.action, expected.type, expected.value.v_num,
                o_decoded.action, o_decoded.type, o_decoded.value.v_num
               );
        res = Ckey_Error_Count;
        goto end;
    }

end:
    return res;
}
