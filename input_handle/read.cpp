#include <cctype>
#include <climits>
#include <cstddef>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>

#include "../utility/mmu.h"
#include "../diff_config.h"
#include "../debug/log.h"
#include "../debug/utilities.h"



void
skip_spaces( const char** pos, const char* end )
{
    assert( pos );
    assert( *pos );
    assert( end );

    while ( *pos < end && **pos == ' '  )
        ( *pos )++;
}


static int
string_to_int ( const char* str )
{
    assert( str );

    int result = 0;

    while( *str )
    {
        result *= CHAR_MAX;

        result += *( str++ );
    }

    return result;
}


static int
get_opera_code ( const char** pos, const char* end )
{
    assert(  pos );
    assert( *pos );
    assert(  end );

    skip_spaces( pos, end );

    if ( *pos >= end )
        return Failure_Diff;

    switch( **pos )
    {
        case '+':
            ( *pos )++;
            return SUM_CODE;
        case '-':
            ( *pos )++;
            return DIF_CODE;
        case '*':
            ( *pos )++;
            return MUL_CODE;
        case '/':
            ( *pos )++;
            return DIV_CODE;
        case '^':
            ( *pos )++;
            return POW_CODE;

        default:
            if ( end - *pos + 1 <= 2 )
                return Failure_Diff;

            int result = 0;

            if ( !strncmp( *pos, "log", 3 ) )
                result =  LOG_CODE;
            else if ( !strncmp( *pos, "cos", 3 ) )
                result =  COS_CODE;
            else if ( !strncmp( *pos, "sin", 3 ) )
                result = SIN_CODE;
            else if ( !strncmp( *pos, "tan", 3 ) )
                result = TAN_CODE;
            else if ( !strncmp( *pos, "ctg", 3 ) )
                result = CTG_CODE;
            else
            {
                printlg( ERROR_DIFF_STYLE "Error: invalid operation type in %s:%d" ERROR_DIFF_END, __FILE__, __LINE__ );
                return Failure_Diff;
            }

            ( *pos ) += 3;
            return result;
    }

}


static node*
get_konst ( diff_man* man, const char** pos, const char* end )
{
    assert( pos );
    assert( *pos );
    assert( end );
    assert( man );
    checkptr( man->status, "ignore_diff" );

    data_type result;
    result.konst = 0;
    int sign = 1;
    char* buff;

    if ( **pos == '-' )
    {
        sign = -1;
        ( *pos )++;
        if ( !( **pos >= '0' && **pos <= '9' ) )
        {
            printdb( "Error: incorrect formula" );
            return nullptr;
        }
    }

    result.konst = strtod( *pos, &buff ) * sign;
    *pos = buff;

    return NewNode( man, CONST_CODE, result, nullptr, nullptr );
}


static node*
read_elem ( diff_man* man, const char** pos, const char* end  )
{
    assert( pos );
    assert( man );
    checkptr( man->status, "ignore_diff" );

    skip_spaces( pos, end );
    if ( *pos >= end ) return nullptr;
    //----------Initialization-------------
    char opera[ MAX_OPERATOR_LENGTH ] = "";
    int temp = 0;
    int count = 0;
    data_type opera_hld;
    opera_hld.opera = 0;

    if ( **pos == '(' )
    {
        ( *pos )++;

        node* left = read_elem( man, pos, end );
        checkptr( left, "Error: can't read left node" );

        opera_hld.opera = get_opera_code( pos, end );
        checkptr( ( opera_hld.opera != Failure_Diff ), "Error: opera code failure" );

        node* right = read_elem( man, pos, end );
        checkptr( right, "Error: can't read right node" );

        skip_spaces( pos, end );
        checkptr( ( *( ( *pos )++ ) == ')' ), "Error: invalid formula, check brackets." );

        return NewNode( man, OPERATION_CODE, opera_hld, left, right );
    }

    if ( ( **pos <= '9' && **pos >= '0' ) || **pos == '-' )
        return get_konst( man, pos, end );

    if ( isalpha( **pos ) )
    {
        data_type varia_hld;
        varia_hld.varia = *( ( *pos )++ );

        return NewNode( man, VARIABLE_CODE, varia_hld, nullptr, nullptr );
    }
    return nullptr;
}


int
handle_read ( diff_man* man )
{
    assert( man );
    checki( man->status, "ignore_diff" );

    printf( "Enter file where to read from: " );
    char filename[ PATH_MAX ] = "";
    scanf( "%127s", filename );





}
