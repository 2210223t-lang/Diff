#include <assert.h>
#include <cmath>
#include <cstddef>

#include "calculate.h"



static bool
calc_func( node* curr, double* result )
{
    assert( curr );
    assert( result );

    if ( curr->type != OPERATION_CODE || !curr->left || curr->left->type != CONST_CODE )
        return false;

    double left = curr->left->data.konst;

    switch ( curr->data.opera )
    {
        case SIN_CODE:
            if ( curr->right )
                return false;
            *result = std::sin( left );
            return true;

        case COS_CODE:
            if ( curr->right )
                return false;
            *result = std::cos( left );
            return true;

        case TAN_CODE:
            if ( curr->right )
                return false;
            *result = std::tan( left );
            return true;

        case CTG_CODE:
            if ( curr->right )
                return false;
            *result = 1.0 / std::tan( left );
            return true;

        default:
            if ( !curr->right || curr->right->type != CONST_CODE )
                return false;

            double right = curr->right->data.konst;
            switch ( curr->data.opera )
            {
                case SUM_CODE:
                    *result = left + right;
                    return true;

                case DIF_CODE:
                    *result = left - right;
                    return true;

                case MUL_CODE:
                    *result = left * right;
                    return true;

                case DIV_CODE:
                    *result = left / right;
                    return true;

                case POW_CODE:
                    *result = std::pow( left, right );
                    return true;

                case LOG_CODE:
                    *result = std::log( right ) / std::log( left );
                    return true;

                default:
                    return false;
            }
    }
}


size_t
count_order ( node* curr, size_t* quantity )
{
    assert( curr );

    size_t temp = 0;
    ( *quantity )++;

    if ( curr->left )
        temp = 1 + count_order( curr->left, quantity );

    if ( curr->right )
        temp = fmax( temp, 1 + count_order( curr->right, quantity ) );

    curr->order = temp;
    return temp;
}


void
input_func ( node* curr, char variable, float val )
{
    assert( curr );

    if ( curr->type == VARIABLE_CODE && curr->data.opera == variable )
    {
        curr->type = CONST_CODE;
        curr->data.konst = val;
    }

    if ( curr->type == OPERATION_CODE )
    {
        if ( curr->left )
            input_func( curr->left,  variable, val );
        if ( curr->right )
            input_func( curr->right, variable, val );
    }
}


static void
set_constant ( node* curr, double value )
{
    assert( curr );

    curr->data.konst = value;
    curr->type = CONST_CODE;
    curr->left = nullptr;
    curr->right = nullptr;
    curr->order = 0;
}


static bool
is_constant ( node* curr, double value )
{
    return curr && curr->type == CONST_CODE && curr->data.konst == value;
}


static void
replace_node ( node* curr, node* replacement )
{
    assert( curr );
    assert( replacement );

    *curr = *replacement;
}


static void
simplify_node ( node* curr )
{
    assert( curr );

    if ( curr->type != OPERATION_CODE )
        return;

    if ( curr->left )
        simplify_node( curr->left );
    if ( curr->right )
        simplify_node( curr->right );

    if ( !curr->left )
        return;

    if ( curr->data.opera != SIN_CODE && curr->data.opera != COS_CODE &&
         curr->data.opera != TAN_CODE && curr->data.opera != CTG_CODE && !curr->right )
        return;

    double value = 0;
    if ( calc_func( curr, &value ) )
    {
        set_constant( curr, value );
        return;
    }

    switch ( curr->data.opera )
    {
        case SUM_CODE:
            if ( is_constant( curr->left, 0 ) )
                replace_node( curr, curr->right );
            else if ( is_constant( curr->right, 0 ) )
                replace_node( curr, curr->left );
            break;

        case DIF_CODE:
            if ( is_constant( curr->right, 0 ) )
                replace_node( curr, curr->left );
            break;

        case MUL_CODE:
            if ( is_constant( curr->left, 0 ) || is_constant( curr->right, 0 ) )
                set_constant( curr, 0 );
            else if ( is_constant( curr->left, 1 ) )
                replace_node( curr, curr->right );
            else if ( is_constant( curr->right, 1 ) )
                replace_node( curr, curr->left );
            break;

        case DIV_CODE:
            if ( is_constant( curr->left, 0 ) )
                set_constant( curr, 0 );
            else if ( is_constant( curr->right, 1 ) )
                replace_node( curr, curr->left );
            break;

        case POW_CODE:
            if ( is_constant( curr->right, 0 ) )
                set_constant( curr, 1 );
            else if ( is_constant( curr->right, 1 ) )
                replace_node( curr, curr->left );
            else if ( is_constant( curr->left, 1 ) )
                set_constant( curr, 1 );
            break;

        default:
            break;
    }
}


void
simplify_func ( node* top, node* curr )
{
    assert( top );
    assert( curr );

    simplify_node( curr );

    size_t quantity = 0;
    count_order( top, &quantity );
}
