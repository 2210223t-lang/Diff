#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>

#include "../utility/mmu.h"
#include "../diff_config.h"



void
skip_spaces( const char** pos, const char* end )
{
    assert( pos );
    assert( *pos );
    assert( end );

    while ( **pos == ' ' && *pos < end )
        ( *pos )++;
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
        case '+': return SUM_CODE;
        case '-': return DIF_CODE;
        case '*': return MUL_CODE;
        case '/': return DIV_CODE;
        case '^': return POW_CODE;
    }

}


static node*
read_elem ( const char** pos, const char* end  )
{
    assert( pos );

    skip_spaces( pos, end );
    if ( *pos > end ) return nullptr;
    //----------Initialization-------------
    char opera[ MAX_OPERATOR_LENGTH ] = "";
    int temp = 0;
    int count = 0;

    if ( **pos == '(' )
    {
        ( *pos )++;

        node* left = read_elem( pos, end );

        int opera = get_opera( pos, end );


    }

    while ( ( ( temp = *( pos++ ) ) != ')' ) && temp !='('   && temp != EOF )
    {


    }

}
//FIXME whole file

static node*
get_node ( FILE* istream )
{
    assert( istream );


}
