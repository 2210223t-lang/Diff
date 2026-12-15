#include <cctype>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

#include "../diff_config.h"
#include "../utility/mmu.h"
#include "../debug/utilities.h"

char* s = nullptr;



static node*
get_e ( diff_man* man, char** c, const char* st );

static node*
get_f ( diff_man* man, char** c, const char* st );


static void
skip_spaces ( diff_man* man, char** c )
{
    assert( man );
    assert( c );
    assert( *c );

    while( **c == ' ' )
        ( *c )++;
}


static bool
cmp_comm ( char** c, const char* func )
{
    int i = 0;
    bool res = true;
    while (  i < strlen( func ) && res )
    {
        if ( *( *c + i ) != *( func + i ) )
            res = false;
        i++;
    }

    if ( res )
        *c += strlen( func );
    return res;
}


static size_t
Getsize ( int fd )
{
    struct stat buf = {};

    fstat( fd, &buf );

    return buf.st_size;
}


static int
find_func ( char** c, bool* one_param )
{
    if ( cmp_comm( c, "log" ) )
    {
        *one_param =  false;
        return LOG_CODE;
    }
    else if ( cmp_comm( c, "sin" ) )
    {
        *one_param = true;
        return SIN_CODE;
    }
    else if ( cmp_comm( c, "cos" ) )
    {
        *one_param = true;
        return COS_CODE;
    }
    else if ( cmp_comm( c, "tan" ) )
    {
        *one_param = true;
        return TAN_CODE;
    }
    else if ( cmp_comm( c, "ctg" ) )
    {
        *one_param = true;
        return CTG_CODE;
    }
    return NOT_AN_OPERA;
}


static node*
get_v ( diff_man* man, char** c, const char* st )
{
    assert( man );
    assert( c );
    assert( *c );
    assert( st );

    return NewNode( man, VARIABLE_CODE, {.varia = *( ( *c )++ ) }, nullptr, nullptr );
}


static node*
get_n ( diff_man* man, char** c, const char* st )
{
    assert( man );
    assert( c );

    float val = 0;
    bool was_dot = false;
    uint32_t power = 0;

    while ( '0' <= **c &&
                   **c <= '9' )
    {
        val = **c - '0' + val * 10;
        ( *c )++;
        if ( was_dot )
            power++;
        if ( **c == '.' && !was_dot )
        {
            was_dot = true;
            ( *c )++;
        }
        else if ( **c == '.' )
        {
            printlg( "Error: incorrect formula in position %d\n\n", *c - st );
            return nullptr;
        }
    }
    return NewNode( man, CONST_CODE, { .konst = val / pow( 10, power ) }, nullptr, nullptr );
}


static node*
get_p ( diff_man* man, char** c, const char* st )
{
    assert( man );
    assert( c );

    node* val = nullptr;

    if ( **c == '(' )
    {
        ( *c )++;
        skip_spaces( man, c );
        checkptr( val = get_e( man, c, st ), "ignore_diff" );
        skip_spaces( man, c );
        checkptr( **c == ')', "Error: missing final quote." );
        ( *c )++;
        val->have_bracket = true;
        return val;
    }
    else if ( isalpha( **c ) )
    {
        return get_f( man, c, st );
    }
    else if ( **c <= '9' && **c >= '0' )
        return get_n( man, c, st );
    else
    {
        printlg( "Error in %d position.\n", *c - st );
        return nullptr;
    }
}


static node*
get_f ( diff_man* man, char** c, const char* st )
{

    bool one_param = false;
    node* val = nullptr;
    int code = find_func( c, &one_param );
    skip_spaces( man, c );

    if ( code != NOT_AN_OPERA )
    {
        checkptr( val = get_p( man, c, st ), "ignore_diff" );
        node* val2 = nullptr;
        if ( !one_param )
        {
            val2 = get_p( man, c, st );
            skip_spaces( man, c );
        }
        return NewNode( man, OPERATION_CODE, {.opera = code }, val, val2 );
    }
    else
        return get_v( man, c, st );
}


static node*
get_pow ( diff_man* man, char** c, const char* st )
{
    node* val = get_p( man, c, st );
    skip_spaces( man, c );

    if ( **c == '^' )
    {
        ( *c )++;
        skip_spaces( man, c );

        node* val2 = get_pow( man, c, st );
        if ( !val || !val2 )
            return nullptr;

        val = NewNode( man, OPERATION_CODE, {.opera = POW_CODE }, val, val2 );
    }

    return val;
}


static node*
get_t ( diff_man* man, char** c, const char* st )
{
    node* val = get_pow( man, c, st );
    checkptr( val, "ignore_diff" );
    skip_spaces( man, c );
    node* val2 = nullptr;

    while ( **c == '*' || **c == '/' )
    {
        char *backup = *c;
        ( *c )++;
        skip_spaces( man, c );
        checkptr( val2 = get_pow( man, c, st ), "ignore_diff" );

        if ( *backup == '*' )
            val = NewNode( man, OPERATION_CODE, {.varia = '*' }, val, val2 );
        else
            val = NewNode( man, OPERATION_CODE, {.varia = '/' }, val, val2 );
    }
    return val;
}


node*
get_e ( diff_man* man, char** c, const char* st )
{
    node* val = get_t( man, c, st );
    skip_spaces( man, c );

    while ( **c == '+' || **c == '-' )
    {
        char *backup = *c;
        ( *c )++;
        skip_spaces( man, c );
        node* val2 = get_t( man, c, st );
        skip_spaces( man, c );

        if ( *backup == '+' )
            val = NewNode( man, OPERATION_CODE, {.opera = '+'}, val, val2 );
        else
            val = NewNode( man, OPERATION_CODE, {.opera = '-'}, val, val2 );
    }
    return val;
}


node*
get_g ( diff_man* man, char *str )
{
    double val = 0;

    char* c = str;
    return get_e( man, &c, c );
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
    checki( fd != -1 , "Error: can't open source file." );

    size_t size = Getsize( fd );

    char* data = ( char* ) mmap( NULL, size, PROT_READ, MAP_PRIVATE, fd, 0 );
    checki( ( data != MAP_FAILED ), "Error: can't mmap source file." );
    close( fd );

    man->func.top = get_g( man, data );

    checki( man->func.top, "Incorrect reading-module work, exited with failure." );

    printlg( "No detected errors in reading module.\n\n" );
    munmap( data, size );
    return Success_Diff;
}
