#include "assert.h"

#include "../diff_config.h"
#include "generate.h"
#include "docs_utility.h"
#include "../debug/utilities.h"



bool
func_seq ( node* curr )
{
    if ( curr->type == OPERATION_CODE &&
       ( curr->data.opera == SUM_CODE || curr->data.opera == MUL_CODE ||
         curr->data.opera == DIF_CODE || curr->data.opera == POW_CODE ) )
        return true;

    return false;
}


static int
print_function_label ( int code )
{
    if ( code == '+' || code == '*' || code == '-' || code == '^' )
    {
        printdoc( "%c", code );
        return Success_Diff;
    }

    switch( code )
    {
        case COS_CODE:
            printdoc( "\\cos" );
            break;
        case SIN_CODE:
            printdoc( "\\sin" );
            break;
        case TAN_CODE:
            printdoc( "\\tan" );
            break;
        case LN_CODE:
            printdoc( "\\ln" );
            break;
        case CTG_CODE:
            printdoc( "\\cot" );
            break;
        case LOG_CODE:
            printdoc( "\\log_{" );
            break;
        case DIV_CODE:
            printdoc( "\\frac{" );
            break;
        default:
            printlg( ERROR_DIFF_STYLE "Error: incorrect data type in %s:%d" ERROR_DIFF_END, __FILE__, __LINE__ );
            return Failure_Diff;
    }
    return Success_Diff;
}


static int
handle_func_out ( node* curr )
{
    assert( curr );

    if ( curr->data.opera == DIV_CODE || curr->data.opera == LOG_CODE )
    {
        print_function_label( curr->data.opera );
        checki( ( print_function( curr->left ) == Success_Diff ), "Error: printing function into docs" );
        if ( curr->data.opera == DIV_CODE )
            printdoc( "}{" );
        else
            printdoc( "}(" );
        checki( ( print_function( curr->right ) == Success_Diff ), "Error: printing function into docs" );
        if ( curr->data.opera == DIV_CODE )
            printdoc( "}" );
        else
            printdoc( ")" );
        return Success_Diff;
    }
    if ( curr->data.opera == POW_CODE )
    {
        printdoc( "{" );
        checki( ( print_function( curr->left ) == Success_Diff ), "Error: printing function into docs" );
        printdoc( "}^{" );
        checki( ( print_function( curr->right ) == Success_Diff ), "Error: printing function into docs" );
        printdoc( "}");
        return Success_Diff;
    }

    if ( func_seq( curr ) )
    {
        checki( ( print_function( curr->left ) == Success_Diff ), "Error: printing function into docs" );
        print_function_label( curr->data.opera );
        checki( ( print_function( curr->right ) == Success_Diff ), "Error: printing function into docs" );
        return Success_Diff;
    }
    else
    {
        print_function_label( curr->data.opera );
        checki( ( print_function( curr->left ) == Success_Diff ), "Error: printing function into docs" );
        return Success_Diff;
    }
}


DIFF_ERROR
print_function ( node* curr )
{
    assert( curr );

    printdoc( "\\left( " );
    switch( curr->type )
    {
        case OPERATION_CODE:
            checki( ( handle_func_out( curr ) == Success_Diff ), "Error: incorrect func handling return value" );
            printdoc( " \\right)" );
            return Success_Diff;

        case CONST_CODE:
            printdoc( "%g", curr->data.konst );
            printdoc( " \\right)" );
            return Success_Diff;

        case VARIABLE_CODE:
            printdoc( "%c", curr->data.varia );
            printdoc( " \\right)" );
            return Success_Diff;

        default:
            printlg( ERROR_DIFF_END "Error: incorrect data type in %s:%d" ERROR_DIFF_END, __FILE__, __LINE__ );
            return Failure_Diff;
    }

    return Success_Diff;
}
