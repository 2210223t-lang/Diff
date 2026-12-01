#include <assert.h>
#include <stdio.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "../debug/log.h"
#include "../diff_config.h"


static const char filename_func[ PATH_MAX ] = "visual/func.dot";
static const char filename_func_out[ PATH_MAX ] = "func.svg";

static const char filename_deri[ PATH_MAX ] = "visual/deri.dot";
static const char filename_deri_out[ PATH_MAX ] = "deri.svg";



void
convert_svg ( const char* out )
{
    char command[ PATH_MAX ] = "dot -Tsvg visual/func.dot -o debug/func.svg";

    snprintf( command, PATH_MAX, "dot -Tsvg visual/func.dot -o debug/%s", out );

    system( command );
}


static void
print_label ( FILE* out, const node* curr )
{
    fputc( '"', out );

    switch( curr->type )
    {
        case CONST_CODE: fprintf( out, "%f", curr->data.konst );
        case VARIABLE_CODE: putc( curr->data.varia, out );
        case OPERATION_CODE:
            switch ( curr->data.opera )
            {
                case LOG_CODE: fputs( "log", out ); break;
                case SIN_CODE: fputs( "sin", out ); break;
                case COS_CODE: fputs( "cos", out ); break;
                case TAN_CODE: fputs( "tan", out ); break;
                case CTG_CODE: fputs( "ctg", out ); break;
                default: putc( curr->data.opera, out ); break;
            }
    }

    fputs( "\"]\n", out );
}


static void
dump_node ( node* curr, FILE* file, size_t* id )
{
    assert( curr );
    assert( file );

    size_t curr_id = ( *id )++;

    fprintf( file, "  n%zd [ shape = ellipse, label = ", curr_id );
    print_label( file, curr );

    if ( curr->left )
    {
        fprintf( file, "  n%zu -> n%zu [ color = \"#05ee5a\", label=\"%s\"];\n",
                    curr_id, *id, "yup" );
        dump_node( curr->left, file, id );
    }
    if ( curr->right )
    {
        fprintf( file, "  n%zu -> n%zu [ color = \"#05ee5a\", label=\"%s\"];\n",
                    curr_id, *id, "nope" );
        dump_node( curr->right, file, id );
    }

}


static int
dump_proceed ( node* top, const char* filename_in, const char* filename_out )
{
    assert( top );

    FILE* file = fopen( filename_in, "w" );
    if ( !file )
        return Failure_Diff;

    fprintf( file, "digraph {\n  graph [ rankdir=TB ];\n" );

    size_t id = 0;
    dump_node( top, file, &id );
    fputs( "}\n", file );

    fclose( file );
    convert_svg( filename_out );
    return Success_Diff;
}



int
handle_paint ( diff_man* man )
{
    assert( man );

    int buf1 = 0, buf2 = 0;

    if ( man->need_dump )
        if ( dump_proceed( man->func.top, filename_func, filename_func_out ) == Failure_Diff ||
             dump_proceed( man->func.top, filename_deri, filename_deri_out ) == Failure_Diff )
             return Failure_Diff;

    return Success_Diff;
}
