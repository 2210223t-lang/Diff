#include <assert.h>
#include <cstddef>
#include <stdlib.h>
#include <sys/types.h>
#include <math.h>

#include "../utility/mmu.h"
#include "../debug/log.h"
#include "../diff_config.h"
#include "../debug/utilities.h"
#include "dsl.h"
#include "../docs/generate.h"
#include "../calculate/calculate.h"



static bool
check_konst ( node* curr )
{
    assert( curr );

    if ( curr->type == CONST_CODE )
        return true;
    if ( curr->type == VARIABLE_CODE )
        return false;

    bool result = true;

    if ( curr->left )
        result *= check_konst( curr->left );
    if ( curr->right )
        result *= check_konst( curr->right );

    return result;
}


node*
get_diff ( diff_man* man, node* curr, bool need_docs, char variable )
{
    assert( curr );
    assert( man );
    checkptr( man->status, "ignore_diff" );


    bool docs_needed = generate_docs( need_docs, curr );
    switch ( curr->type )
    {
        case     CONST_CODE: return NewNode( man, CONST_CODE, data_type{ .konst = 0 }, 0, 0 );
        case  VARIABLE_CODE:
            if ( variable != '\0' )
                if ( curr->data.varia != variable )
                    return __KON( 0 );
            return NewNode( man, CONST_CODE, data_type{ .konst = 1 }, 0, 0 );
        case OPERATION_CODE:
            switch ( curr->data.opera )//TODO maybe add choosing func by the func pointer?
            {
                case '+': return __ADD( __DL, __DR );
                case '-': return __SUB( __DL, __DR );
                case '*': return __ADD( __MUL( __DL, __CR ), __MUL( __CL, __DR ) );
                case '/': return __DDIV( curr->left, curr->right );
                case '^':
                    if ( __CR->type == CONST_CODE )
                        return __MUL( __CR, __MUL( __DL, __POW( __CL, __KON( __CR->data.konst - 1 ) ) ) );
                    else if ( __CL->type == CONST_CODE )
                        return __MUL( __POW( __CL, __CR ), __MUL( __LN( __CL ), __DR ) );
                    else
                        return __MUL( __POW( __CL, __CR ),
                               __ADD( __MUL( __DR, __LN( __CL ) ), __DIV( __MUL( __CR, __DL ), __CL ) ) );
                case LOG_CODE:
                    if ( check_konst( __CL ) )
                        return __DIV( __DR, __MUL( __CR, __LN( __CL ) ) );
                    else
                        return __DDIV( __LN( curr->right ), __LN( curr->left ) );
                case SIN_CODE: return __MUL( __DL, __COS( __CL ) );
                case COS_CODE: return __MUL( __DL, __NEG( __SIN( __CL ) ) );
                case TAN_CODE: return __DIV( __DL, __SQR( __COS( __CL ) ) );
                case CTG_CODE: return __DIV( __MUL( __KON( -1 ), __DL ), __SQR( __SIN( __CL ) ) );
                case LN_CODE: return __DLN( curr->left );

                default:
                    man->status = false;
                    printlg( "Failure: incorrect data value: <%d> with type %d\n", curr->data, curr->type );
                    return nullptr;
            }

        default:
            man->status = false;
            printlg( "Failure: incorrect datatype: <%d>\n", curr->type );
            return nullptr;
    }
}


DIFF_ERROR
handle_diff ( diff_man* man )
{
    assert( man );
    checki( man->status, "ignore_diff" );

    char ans[ 5 ] = "";
    int count = 0;
    man->deri.top = man->func.top;

    printf( "Which order do you want to calculate: " );
    scanf( "%d", &count );

    printf( "If you want to find derivative of 1 variable, type variable.\n"
            "Otherwise print nope.\n" );
    scanf( "%4s", ans );

    if ( *( ans + 1 ) != '\0' )
        *ans = '\0';
    for ( int i = 0; i < count; i++ )
        man->deri.top = get_diff( man, man->deri.top, man->need_docs, *ans );

    if ( man->status )
    {
        printlg( "Handle diff success exit.\n" );
        man->deri.quantity = 0;
        count_order( man->deri.top, &man->deri.quantity );
        return Success_Diff;
    }

    return Failure_Diff;
}
