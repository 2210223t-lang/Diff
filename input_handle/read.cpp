#include <cctype>
#include <climits>
#include <cstddef>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include "sys/stat.h"
#include "fcntl.h"
#include "unistd.h"
#include "sys/mman.h"

#include "../utility/mmu.h"
#include "../diff_config.h"
#include "../debug/log.h"
#include "../debug/utilities.h"



static size_t
Getsize( int fd )
{
    struct stat buf = {};

    fstat( fd, &buf );

    return buf.st_size;
}


void
skip_spaces( char** pos, const char* end )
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
get_opera_code ( char** pos, const char* end )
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
get_konst ( diff_man* man, char** pos, const char* end )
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
    }
    if ( !( **pos >= '0' && **pos <= '9' ) )
    {
        printdb( "Error: incorrect formula" );
        return nullptr;
    }

    result.konst = strtod( *pos, &buff ) * sign;
    *pos = buff;

    return NewNode( man, CONST_CODE, result, nullptr, nullptr );
}


static node*
read_elem ( diff_man* man, char** pos, const char* end  )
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
    data_type opera_hld = { .opera = 0 };
    node* left = 0;
    node* right = 0;

    if ( **pos == '(' )
    {
        ( *pos )++;

        left = read_elem( man, pos, end );
        checkptr( left, "Error: can't read left node" );

        opera_hld.opera = get_opera_code( pos, end );
        checkptr( ( opera_hld.opera != Failure_Diff ), "Error: opera code failure" );

        right = read_elem( man, pos, end );
        checkptr( right, "Error: can't read right node" );

        skip_spaces( pos, end );
        checkptr( ( *( ( *pos )++ ) == ')' ), "Error: invalid formula, check brackets." );
        return NewNode( man, OPERATION_CODE, opera_hld, left, right );
    }

    if ( ( **pos <= '9' && **pos >= '0' ) || **pos == '-' )
        return get_konst( man, pos, end );

    if ( isalpha( **pos ) && !isalpha( *( ( *pos ) + 1 ) ) )
    {
        data_type varia_hld;
        varia_hld.varia = *( ( *pos )++ );

        return NewNode( man, VARIABLE_CODE, varia_hld, nullptr, nullptr );
    }

    if ( ( opera_hld.opera = get_opera_code( pos, end ) ) == LOG_CODE || opera_hld.opera == SIN_CODE || opera_hld.opera == COS_CODE ||
           opera_hld.opera == TAN_CODE || opera_hld.opera == CTG_CODE )
    {
        skip_spaces( pos, end );

        left = read_elem( man, pos, end );
        skip_spaces( pos, end );

        right = nullptr;
        if ( opera_hld.opera == LOG_CODE )
            right = read_elem( man, pos, end );

        return NewNode( man, OPERATION_CODE, opera_hld, left, right );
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

    int fd = open( filename, O_RDONLY );
    checki( fd, "Error: can't open source file." );

    size_t size = Getsize( fd );

    char* data = ( char* ) mmap( NULL, size, PROT_READ, MAP_PRIVATE, fd, 0 );
    checki( ( data != MAP_FAILED ), "Error: can't mmap source file." );
    char* cursor = data;
    close( fd );

    man->func.top = read_elem( man, &cursor, data + size );

    checki( man->func.top, "Incorrect reading-module work, exited with failure." );

    printlg( "No detected errors in reading module.\n\n" );
    munmap( data, size );
    return Success_Diff;
}
