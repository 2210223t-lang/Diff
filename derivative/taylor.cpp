#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "derivative.h"
#include "dsl.h"
#include "../utility/mmu.h"
#include "../calculate/calculate.h"


static bool
find_variable ( const node* curr, char* variable )
{
    if ( !curr )
        return true;

    if ( curr->type == VARIABLE_CODE )
    {
        char name = ( char ) curr->data.varia;
        if ( *variable && *variable != name )
            return false;

        *variable = name;
        return true;
    }

    return find_variable( curr->left, variable ) && find_variable( curr->right, variable );
}


static node*
copy_tree ( diff_man* man, const node* curr )
{
    if ( !curr )
        return nullptr;

    node* left = copy_tree( man, curr->left );
    node* right = copy_tree( man, curr->right );
    return NewNode( man, curr->type, curr->data, left, right );
}


DIFF_ERROR
handle_taylor ( diff_man* man )
{
    assert( man );
    assert( man->func.top );

    char variable = '\0';
    if ( !find_variable( man->func.top, &variable ) )
    {
        fprintf( stderr, "Taylor expansion requires a single variable.\n" );
        return Failure_Diff;
    }

    double point = 0;
    printf( "Choose point for taylor: " );
    if ( scanf( "%lf", &point ) != 1 || !isfinite( point ) )
        return Failure_Diff;

    node* deriv = man->func.top;
    node* curr = nullptr;
    node* power = nullptr;
    node* letter = NewNode( man, VARIABLE_CODE, {.varia = variable ? variable : 'x' }, nullptr, nullptr );
    node* shift = __SUB( letter, __KON( point ) );
    double fact = 1;

    for ( size_t i = 0; i <= TAYLOR_DEPTH; i++ )
    {
        double koef = 0;
        if ( !input_func( deriv, variable, point, &koef ) || !isfinite( koef ) )
            return Failure_Diff;

        if ( i == 0 )
            curr = __KON( koef );
        else
        {
            power = ( i == 1 ) ? shift : __MUL( power, shift );
            if ( koef != 0 )
                curr = __ADD( curr, __MUL( __KON( koef / fact ), power ) );
        }

        if ( !curr || !man->status )
            return Failure_Diff;

        if ( i < TAYLOR_DEPTH )
        {
            deriv = get_diff( man, deriv, false, variable );
            if ( !deriv )
                return Failure_Diff;

            deriv = copy_tree( man, deriv );
            if ( !deriv || !man->status )
                return Failure_Diff;
            simplify_func( deriv );

            fact *= i + 1;
        }
    }

    man->tayl.top = curr;
    man->tayl.quantity = 0;
    count_order( curr, &man->tayl.quantity );
    return Success_Diff;
}
