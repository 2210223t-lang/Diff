#include <stdio.h>

#include "docs_utility.h"


DIFF_ERROR
print_func_gnu ( FILE* stream, const node* curr )
{
    if ( !stream || !curr )
        return Failure_Diff;

    if ( curr->type == CONST_CODE )
    {
        fprintf( stream, "(%.5e)", curr->data.konst );
        return Success_Diff;
    }

    if ( curr->type == VARIABLE_CODE )
    {
        fputs( "x", stream );
        return Success_Diff;
    }

    if ( curr->type != OPERATION_CODE || !curr->left )
        return Failure_Diff;

    const char* func = nullptr;
    switch ( curr->data.opera )
    {
        case SIN_CODE: func = "sin"; break;
        case COS_CODE: func = "cos"; break;
        case TAN_CODE: func = "tan"; break;
        case LN_CODE:  func = "log"; break;

        case CTG_CODE:
            fprintf( stream, "(1.0/tan(" );
            if ( print_func_gnu( stream, curr->left ) != Success_Diff )
                return Failure_Diff;
            fprintf( stream, "))" );
            return Success_Diff;

        default:
            break;
    }

    if ( func )
    {
        fprintf( stream, "%s(", func );
        if ( print_func_gnu( stream, curr->left ) != Success_Diff )
            return Failure_Diff;
        fputs( ")", stream );
        return Success_Diff;
    }

    if ( !curr->right )
        return Failure_Diff;

    if ( curr->data.opera == LOG_CODE )
    {
        fprintf( stream, "(log(" );
        if ( print_func_gnu( stream, curr->right ) != Success_Diff )
            return Failure_Diff;
        fprintf( stream, ")/log(" );
        if ( print_func_gnu( stream, curr->left ) != Success_Diff )
            return Failure_Diff;
        fprintf( stream, "))" );
    }
    else
    {
        const char* opera = nullptr;
        switch ( curr->data.opera )
        {
            case SUM_CODE: opera = "+"; break;
            case DIF_CODE: opera = "-"; break;
            case MUL_CODE: opera = "*"; break;
            case DIV_CODE: opera = "/"; break;
            case POW_CODE: opera = "**"; break;
            default: return Failure_Diff;
        }

        fprintf( stream, "(" );
        if ( print_func_gnu( stream, curr->left ) != Success_Diff )
            return Failure_Diff;
        fprintf( stream, "%s", opera );
        if ( print_func_gnu( stream, curr->right ) != Success_Diff )
            return Failure_Diff;
        fprintf( stream, ")" );
    }

    return Success_Diff;
}
