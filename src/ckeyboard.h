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

#include <assert.h>
#include <stdint.h>
#include <stdbool.h>

#ifndef CKEY_PREFIX
#define CKEY_PREFIX
#endif /* ifndef CKEY_PREFIX */

#if defined(__cplusplus)
#define CKEY_STATIC_ASSERT static_assert
#else
#define CKEY_STATIC_ASSERT _Static_assert
#endif

#define CKEY_V_MAJOR 1u
#define CKEY_V_MINOR 0u
#define CKEY_V_PATCH 0u

#define CKEY_ACTION_OFFSET ( 0U )
#define CKEY_BUTTON_OFFSET ( 4U )

#define CKEY_ENCODED_SIZE ( 2U )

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

    Ckey_Error_Unexpected           = 5,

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

typedef struct
{
    uint8_t data[CKEY_ENCODED_SIZE];
}CKey_UserReqEncoded;
typedef uint8_t CKey_Value;

typedef struct
{
    Ckey_Action action;
    Ckey_Button type;
    union Ckey_UserReqValue
    {
        Ckey_Number v_num;
        Ckey_Special v_special;
        CKey_Value v_l_u_alph;
    }value;
}CKey_UserReq;

CKEY_STATIC_ASSERT(sizeof(CKey_UserReqEncoded) == CKEY_ENCODED_SIZE,
        "Invalid encoded request size");
CKEY_STATIC_ASSERT(Ckey_Action_Count <= 0x10, "Exceded Action max number");
CKEY_STATIC_ASSERT(Ckey_Button_Count <= 0x10, "Exceded Button type max number");

CKEY_STATIC_ASSERT(Ckey_Number_Count <= 0x100, "Exceded number Character max number");
CKEY_STATIC_ASSERT(Ckey_Special_Count <= 0x100, "Exceded special Character max number");

CKEY_PREFIX uint32_t
ckey_version(void);

CKEY_PREFIX Ckey_Error
ckey_encode(CKey_UserReqEncoded *const o_encoded, const CKey_UserReq* const req);

CKEY_PREFIX Ckey_Error
ckey_decode(const CKey_UserReqEncoded o_encoded, CKey_UserReq* const req);




#ifdef CKEYBOARD_IMPLEMENTATION

#ifdef __cplusplus
#error "The implementation must be compiled as C; only the interface supports C++."
#endif

static inline bool
ckey_is_valid_action(const unsigned int action);

static inline Ckey_Error
ckey_is_valid_button(const unsigned int button, const unsigned int value);

CKEY_PREFIX uint32_t
ckey_version(void)
{
    return (CKEY_V_MAJOR << 16) | (CKEY_V_MINOR << 8) | (CKEY_V_PATCH << 0);
}

CKEY_PREFIX Ckey_Error
ckey_encode(CKey_UserReqEncoded *const o_encoded, const CKey_UserReq* const req)
{
    Ckey_Error res = Ckey_Error_None;
    CKey_UserReqEncoded encoded = {0};
    uint32_t action, button ,value;

    if ( !o_encoded || !req )
    {
        res = Ckey_Error_InvalidInput;
        goto end;
    }

    action = (uint32_t) req->action;
    button = (uint32_t) req->type;

    if ( !ckey_is_valid_action(action) )
    {
        res = Ckey_Error_InvalidAction;
        goto end;
    }

    switch ( ( Ckey_Button) req->type )
    {

        case Ckey_Button_Ualphabet:
            {
                value = (uint32_t) req->value.v_l_u_alph;
            }break;
        case Ckey_Button_Lalphabet:
            {
                value = (uint32_t) req->value.v_l_u_alph;
            }break;
        case Ckey_Button_Numeric:
            {
                value = (uint32_t) req->value.v_num;
            }break;
        case Ckey_Button_Special:
            {
                value = (uint32_t) req->value.v_special;
            }break;
        case Ckey_Button_Count:
        default:
            {
                res = Ckey_Error_InvalidButtType;
                goto end;
            }break;
    }

    if ( (res = ckey_is_valid_button(button, value)) != Ckey_Error_None )
    {
        goto end;
    }

    encoded.data[0] =
        (uint8_t) (( action << CKEY_ACTION_OFFSET ) | ( button << CKEY_BUTTON_OFFSET ) );
    encoded.data[1] = (uint8_t) ( value ); 

    *o_encoded = encoded;


end:
    return res;
}

CKEY_PREFIX Ckey_Error
ckey_decode(const CKey_UserReqEncoded encoded, CKey_UserReq* const o_req)
{
    Ckey_Error res = Ckey_Error_None;
    CKey_UserReq decoded = {0};
    unsigned int action, button, value;


    if ( !o_req )
    {
        res = Ckey_Error_InvalidInput;
        goto end;
    }

    action  = (encoded.data[0] >> CKEY_ACTION_OFFSET) & 0x0F;
    button  = (encoded.data[0] >> CKEY_BUTTON_OFFSET) & 0x0F;
    value   = (uint32_t) (encoded.data[1] );

    if ( !ckey_is_valid_action( action ) )
    {
        res = Ckey_Error_InvalidAction;
        goto end;
    }

    if ( (res = ckey_is_valid_button( button, value)) != Ckey_Error_None )
    {
        goto end;
    }

    decoded.action       = (Ckey_Action) action;
    decoded.type         = (Ckey_Button) button;
    switch ( (Ckey_Button) button )
    {

        case Ckey_Button_Ualphabet:
        case Ckey_Button_Lalphabet:
            {
                decoded.value.v_l_u_alph = (CKey_Value) value;
            }break;
        case Ckey_Button_Numeric:
            {
                decoded.value.v_num= (Ckey_Number) value;
            }break;
        case Ckey_Button_Special:
            {
                decoded.value.v_special = (Ckey_Special) value;
            }break;
        default:
            assert(0 && "unreachable");
            res = Ckey_Error_Unexpected;
            goto end;
    }

    *o_req = decoded;

end:
    return res;
}

static inline bool
ckey_is_valid_action(unsigned const int action)
{
    bool res = false;

    res = action < Ckey_Action_Count;

    return res;
}

static inline Ckey_Error
ckey_is_valid_button(const unsigned int button, const unsigned int value)
{
    Ckey_Error res = Ckey_Error_None;
    unsigned int min, max;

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
        default:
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
