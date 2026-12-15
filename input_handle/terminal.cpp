#include <assert.h>
#include <getopt.h>

#include "../debug/log.h"
#include "../diff_config.h"
#include "../utility/mmu.h"
#include "../debug/utilities.h"
#include "read.h"
#include "../derivative/derivative.h"
#include "../visual/diff_vis.h"
#include "../docs/generate.h"
#include "../derivative/taylor.h"
////g for graph
////d for docs



static int
init_man ( diff_man* man )
{
    assert( man );

    man->status = true;
    init_mmu( man );

    return man->status;
}


static DIFF_ERROR
destr_man ( diff_man* man )
{
    assert( man );

    if ( free_mmu( man ) == Failure_Diff || man->status == false )
        return Failure_Diff;

    *man = {};
    return Success_Diff;
}


void
terminal_proceed ( int argc, char** argv )
{

    int c = 0;

    diff_man man = {};
    if ( init_man( &man ) == Failure_Diff )
        return;

    while ( ( c = getopt( argc, argv, "gds:" ) ) != -1 )
    {
        switch( c )
        {
            case 'g': man.need_dump = true; break;
            case 'd':
                man.need_docs = true;
                break;
            default:
                printdb( "Error: parsing invalid option." );
                return;
        }
    }
    if ( handle_read( &man ) == Failure_Diff  )
        return;

    if ( start_gener( man.need_docs, man.func.top ) == Failure_Diff )
        return;

    if ( handle_diff( &man ) == Failure_Diff )
        return;

    if ( handle_taylor( &man ) == Failure_Diff )
        return;

    if ( handle_paint( &man ) == Failure_Diff )
        return;

    exit_gener( &man, man.need_docs );

    if ( destr_man( &man ) == Failure_Diff )
        printdb( "Program exited with few errors, check log-file" );
}
