#include <assert.h>
#include <cmath>
#include <math.h>

#include "../diff_config.h"
#include "../utility/mmu.h"



static float
calc_func( node* curr )
{
    if ( curr->type == OPERATION_CODE && curr->left->type == CONST_CODE )
    {
        switch ( curr->data.opera )//TODO maybe add choosing func by the func pointer?
            {
                case LOG_CODE: return log( curr->left->data.konst );
                case SIN_CODE: return sin( curr->left->data.konst );;
                case COS_CODE: return cos( curr->left->data.konst );;
                case TAN_CODE: return tan( curr->left->data.konst );;
                case CTG_CODE: return 1 / tan( curr->left->data.konst );
                default:
                    if ( curr->right && curr->right->type != CONST_CODE )
                        return NAN;
                    switch( curr->data.opera )
                    {
                        case '+': return      curr->left->data.konst + curr->right->data.konst;
                        case '-': return      curr->left->data.konst - curr->right->data.konst;
                        case '*': return      curr->left->data.konst * curr->right->data.konst;
                        case '/': return      curr->left->data.konst / curr->right->data.konst;
                        case '^': return pow( curr->left->data.konst , curr->right->data.konst );
                        default:  return NAN;
                    }
            }
    }
    return NAN;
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


void
simplify_func ( node* top, node* curr )
{
    assert( curr );

    if ( curr->type == OPERATION_CODE )
    {
        if ( curr->order == 1 && curr->left->type == CONST_CODE && curr->right->type == CONST_CODE )
        {
            curr->data.konst = calc_func( curr );
            curr->type = CONST_CODE;
        }
        else if ( curr->left->type == CONST_CODE && curr->left->data.konst == 0 &&
                ( curr->data.opera ==   MUL_CODE || curr->data.opera == DIV_CODE ) )
        {
            curr->data.konst = 0;
            curr->type = CONST_CODE;
        }
        else if ( curr->right && curr->right && curr->right->type == CONST_CODE && curr->right->data.konst == 0 )
        {
            if ( curr->right->data.opera == DIV_CODE )
            {
                curr->data.konst = INFINITY;
                curr->type = CONST_CODE;
            }
            if ( curr->right->data.opera == MUL_CODE )
            {
                curr->data.konst = 0;
                curr->type = CONST_CODE;
            }
        }
        else
        {
            if ( curr->left->type == OPERATION_CODE )
                simplify_func( top, curr->left );
            if ( curr->right && curr->right->type == OPERATION_CODE )
                simplify_func( top, curr->right );

            size_t quantity = 0;
            count_order( curr, &quantity );
            simplify_func( top, curr );
        }
    }
}
