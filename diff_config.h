#pragma once

#include <cstddef>
#include <stdlib.h>

//----------mmu presets-------------
const size_t ZONE_MAX_QUANTITY = 20;
const size_t MMU_INIT_QUANTITY = 1;
//----------------------------------

//-------------default sizes-------------
const size_t VARIABLE_ELEM_BYTESIZE  = 4;
const size_t OPERATION_ELEM_BYTESIZE = 1;
const size_t CONST_ELEM_BYTESIZE     = 8;
//---------------------------------------

//--------Type's codes--------
const char VARIABLE_CODE  = 1;
const char OPERATION_CODE = 2;
const char CONST_CODE     = 3;
//----------------------------

//-----------Global const------------
const size_t MAX_OPERATOR_LENGTH = 5;
const size_t TAYLOR_DEPTH = 5;
//-----------------------------------

enum
operation_codes
{
    NOT_AN_OPERA = 0,
    LOG_CODE = 'l',
    COS_CODE = 'c',
    SIN_CODE = 's',
    TAN_CODE = 't',
    CTG_CODE = 'g',
    MUL_CODE = '*',
    SUM_CODE = '+',
    DIF_CODE = '-',
    POW_CODE = '^',
    DIV_CODE = '/',
    LN_CODE = 'n',
};

enum
DIFF_ERROR
{
    Success_Diff = 0,
    Failure_Diff = -1,
};

union
data_type
{
    double konst;
    int   varia;
    int   opera;
};

struct
node
{
    data_type data;
    size_t   order;
    node*     left;
    node*    right;
    int       type;
    bool have_bracket;
};

struct
zone
{
    node* data;
    size_t quantity;
};

struct
zone_man
{
    zone* zones;
    size_t quantity;
    size_t capacity;
};

struct
mmu
{
    zone_man zone;
    bool     stat;
};

struct
tree_diff
{
    node* top;
    size_t quantity;
};

struct
diff_man
{
    tree_diff func;
    tree_diff deri;
    tree_diff tayl;
    mmu diff_mmu;
    bool status;
    bool need_docs;
    bool need_dump;
};
