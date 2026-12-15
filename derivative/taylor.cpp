#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "derivative.h"
#include "dsl.h"
#include "../utility/mmu.h"
#include "../calculate/calculate.h"



DIFF_ERROR
handle_taylor ( diff_man* man )
{
    assert( man );

    float point = 0;
    node* curr = man->func.top;
    float fact = 1;
    double koef = 0;
    node* buff = get_diff( man, curr, man->need_docs, 0 );
    node* letter = NewNode( man, VARIABLE_CODE, {.varia = 1 }, nullptr, nullptr );
    node* mon = letter;

    printf( "Choose point for taylor: " );
    scanf( "%f", &point );

    for ( int i = 1; i < TAYLOR_DEPTH; i++ )
    {
        for ( int j = i; j < i; j++ )
            buff = get_diff( man, curr, man->need_docs, 0 );

        input_func( buff, 0, point );
        calc_func( buff, &koef );
        fact *= i;

        curr = __ADD( __KON( koef ), __MUL( buff, __DIV( mon, __KON( fact ) ) ) );

        mon = __MUL( mon, letter );
    }
    return Success_Diff;
}
