/*
* This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
*
* You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>.
*
*
* Author: Alberto Damo (alberto.damo_dev@proton.me)
* date: 2026-12-26
*
* repository: https://github.com/mrmonopoly-cyber/CKeyboard.git
*/

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <limits.h>

#ifndef CKEY_PREFIX
#define CKEY_PREFIX
#endif /* ifndef CKEY_PREFIX */

#define CKEY_V_MAJOR 1u
#define CKEY_V_MINOR 0u
#define CKEY_V_PATCH 0u

#define CKEY_VERSION ( (uint32_t) (CKEY_V_MAJOR << 16) | (CKEY_V_MINOR << 8) | (CKEY_V_PATCH << 0) )

#define CKEY_ACTION_OFFSET ( 0U )
#define CKEY_BUTTON_OFFSET ( 4U )
#define CKEY_BVALUE_OFFSET ( 8U )

#define CKEY_ACTION_MASK ( 0x000FU )
#define CKEY_BUTTON_MASK ( 0x00F0U )
#define CKEY_BVALUE_MASK ( 0xFF00U )

#ifdef __cplusplus
extern "C"
{
#endif /* ifdef __cplusplus */

typedef enum
{
    Ckey_Error_None                 = 0,
    Ckey_Error_InvalidInput         = 1,
    Ckey_Error_InvalidAction        = 2,
    Ckey_Error_InvalidButtType      = 3,
    Ckey_Error_InvalidButtValue     = 4,

    Ckey_Error_Count
}Ckey_Error;

typedef enum 
{
    Ckey_Button_Ualphabet           = 0,     // A,B,C,...,Z
    Ckey_Button_Lalphabet           = 1,     // a,b,c,...,z
    Ckey_Button_Numeric             = 2,     // 0,1,2,3,4,5,6,7,8,9
    Ckey_Button_Special             = 3,     // LSHIFT,RSHIFT, LCTRL, RCTRL, LALT, RALT, PG_UP, ...
    
    Ckey_Button_Count
}Ckey_Button;

typedef enum
{
    Ckey_Action_Press               = 0,
    Ckey_Action_Release             = 1,
    Ckey_Action_Click               = 2,

    Ckey_Action_Count
}Ckey_Action;

typedef enum
{
    Ckey_Number_0                   = 0,
    Ckey_Number_1                   = 1,
    Ckey_Number_2                   = 2,
    Ckey_Number_3                   = 3,
    Ckey_Number_4                   = 4,
    Ckey_Number_5                   = 5,
    Ckey_Number_6                   = 6,
    Ckey_Number_7                   = 7,
    Ckey_Number_8                   = 8,
    Ckey_Number_9                   = 9,

    Ckey_Number_Count
}Ckey_Number;

typedef enum
{
    Ckey_Special_LCtrl              = 0,
    Ckey_Special_RCtrl              = 1,
    Ckey_Special_LShift             = 2,
    Ckey_Special_RShift             = 3,
    Ckey_Special_LAlt               = 4,
    Ckey_Special_RAlt               = 5,

    Ckey_Special_Count
}Ckey_Special;

//INFO: big endian
typedef uint16_t CKey_UserReqEncoded;
typedef uint8_t CKey_Value;

typedef struct
{
    Ckey_Action action;
    Ckey_Button type;
    union Ckey_UserReqValue
    {
        Ckey_Number v_num;
        Ckey_Special v_special;
        char v_l_u_alph;

        uint32_t raw;
    }value;
}CKey_UserReq;

CKEY_PREFIX uint32_t
ckey_version(void);

CKEY_PREFIX Ckey_Error
ckey_encode(CKey_UserReqEncoded *const o_encoded, const CKey_UserReq* const req);

CKEY_PREFIX Ckey_Error
ckey_decode(const CKey_UserReqEncoded *const o_encoded, CKey_UserReq* const req);







#ifdef CKEYBOARD_IMPLEMENTATION

static inline bool is_big_endian(void);
static inline unsigned int swap_endian32(const unsigned int num);

static inline bool is_valid_action(const unsigned int action);
static inline Ckey_Error is_valid_button(const unsigned int button, const unsigned int value);

CKEY_PREFIX uint32_t
ckey_version(void)
{
    return (CKEY_V_MAJOR << 16) | (CKEY_V_MINOR << 8) | (CKEY_V_PATCH << 0);
}

CKEY_PREFIX Ckey_Error
ckey_encode(CKey_UserReqEncoded *const o_encoded, const CKey_UserReq* const req)
{
    Ckey_Error res = Ckey_Error_None;
    CKey_UserReqEncoded encoded = 0;
    uint32_t action = (uint32_t) req->action;
    uint32_t button = (uint32_t) req->type;
    uint32_t value = (uint32_t) req->value.raw;

    if ( !o_encoded || !req )
    {
        res = Ckey_Error_InvalidInput;
        goto end;
    }

    if ( !is_valid_action(action) )
    {
        res = Ckey_Error_InvalidAction;
        goto end;
    }

    if ( (res = is_valid_button(button, value)) != Ckey_Error_None )
    {
        goto end;
    }

    encoded |= (CKey_UserReqEncoded) ( action << CKEY_ACTION_OFFSET );
    encoded |= (CKey_UserReqEncoded) ( button << CKEY_BUTTON_OFFSET );
    encoded |= (CKey_UserReqEncoded) ( value << CKEY_BVALUE_OFFSET  ); 

    *o_encoded = encoded;


end:
    return res;
}

CKEY_PREFIX Ckey_Error
ckey_decode(const CKey_UserReqEncoded *const encoded, CKey_UserReq* const o_req)
{
    Ckey_Error res = Ckey_Error_None;
    CKey_UserReqEncoded raw = *encoded;

    if ( !encoded || !o_req )
    {
        res = Ckey_Error_InvalidInput;
        goto end;
    }

    o_req->action       = (Ckey_Action) ((raw & CKEY_ACTION_MASK) >> CKEY_ACTION_OFFSET);
    o_req->type         = (Ckey_Button) ((raw & CKEY_BUTTON_MASK) >> CKEY_BUTTON_OFFSET);
    o_req->value.raw    = (uint32_t) ((raw & CKEY_BVALUE_MASK) >> CKEY_BVALUE_OFFSET);

end:
    return res;
}

static inline bool is_big_endian(void)
{
    int temp = 0x1;

    char *check = (char *)&temp;

    return *check == 0;
}

static inline uint32_t swap_endian32(const uint32_t num)
{
    uint32_t temp = 0;
#if defined(__GNUC__) ||  defined (__clang__)
    temp = __builtin_bswap32(num);
#else
    temp =
        ( (num >> 24) & 0xffu )        |   // byte 3 to 0
        ( (num << 8)  & 0xff0000u )    |   // byte 1 to 2
        ( (num >> 8)  & 0xff00u )      |   // byte 2 to 1
        ( (num << 24) & 0xff000000u )  ;   // byte 0 to 3
#endif
    return temp;
}


static inline bool is_valid_action(unsigned const int action)
{
    bool res = false;

    res = action < Ckey_Action_Count;

    return res;
}

static inline Ckey_Error is_valid_button(const unsigned int button, const unsigned int value)
{
    Ckey_Error res = Ckey_Error_None;
    unsigned int min = UINT_MAX;
    unsigned int max = 0;

    switch ( (Ckey_Button) button)
    {
        case Ckey_Button_Ualphabet:
            {
                min = 'A';
                max = 'Z';
            }break;
        case Ckey_Button_Lalphabet:
            {
                min = 'a';
                max = 'z';
            }break;
        case Ckey_Button_Numeric:
            {
                min = Ckey_Number_0;
                max = Ckey_Number_9;
            }break;
        case Ckey_Button_Special:
            {
                min = 0;
                max = Ckey_Special_Count - 1;
            }break;
        case Ckey_Button_Count:
            {
                res = Ckey_Error_InvalidButtType;
                goto end;
            }break;
    }

    if ( value < min || value > max )
    {
        res = Ckey_Error_InvalidButtValue;
        goto end;
    }

end:
    return res;
}

#endif /* ifdef CKEYBOARD_IMPLEMENTATION */

#ifdef __cplusplus
}
#endif /* ifdef __cplusplus */
