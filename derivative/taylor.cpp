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

    printf( "Choose point for taylor: " );
    scanf( "%f", &point );
    node* mon = __SUB( letter, __KON( point ) );

    for ( int i = 1; i < TAYLOR_DEPTH; i++ )
    {
        for ( int j = 1; j < i; j++ )
            buff = get_diff( man, curr, man->need_docs, 0 );

        input_func( buff, 0, point );
        calc_func( buff, &koef );
        fact *= i;

        curr = __ADD( curr, __MUL( __KON( koef ), __DIV( __POW( mon, __KON( ( double ) i ) ), __KON( fact ) ) ) );
        mon = __MUL( mon, letter );
    }
    man->tayl.top = curr;
    return Success_Diff;
}
