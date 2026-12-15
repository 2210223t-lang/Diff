#include <assert.h>
#include <stdlib.h>

#include "../diff_config.h"
#include "../debug/log.h"
#include "../debug/utilities.h"



//-------------------Initialization----------------------
DIFF_ERROR
init_mmu ( diff_man* man )
{
    assert( man );
    checki( man->status, "ignore_diff" );

    zone_man* ptr = &man->diff_mmu.zone;

    ptr->zones = ( zone* ) calloc( MMU_INIT_QUANTITY, sizeof( zone ) );
    if ( !ptr->zones )
    {
        printdb( "Failure: can't allocate enough memory" );
        man->status = false;
        return Failure_Diff;
    }

    ptr->zones[ 0 ].data = ( node* ) calloc( ZONE_MAX_QUANTITY, sizeof( node ) );
    if ( !ptr->zones[ 0 ].data )
    {
        printdb( "Failure: can't allocate enough memory" );
        man->status = false;
        return Failure_Diff;
    }

    ptr->quantity = 1;
    ptr->zones[ 0 ].quantity = 0;
    man->diff_mmu.stat = true;
    ptr->capacity = 1;

    return Success_Diff;
}


//---------------Locating--------------
static DIFF_ERROR
add_zone ( zone_man* ptr )
{
    assert( ptr );

    if ( ptr->capacity <= ptr->quantity )
    {
        zone* temp = ( zone* ) realloc( ptr->zones, sizeof ( zone ) * 2 * ptr->capacity );
        fprintf( stderr, "%zu\n", ptr->capacity );
        checki( temp, "Failure: can't reallocate mmu's zone." );
        ptr->zones = temp;
        ptr->capacity *= 2;
    }

    node* temp_arr = ( node* ) calloc( ZONE_MAX_QUANTITY, sizeof( node ) );
    checki( temp_arr, "Failure: can't locate new zone for mmu." );

    ptr->zones[ ptr->quantity ].data = temp_arr;
    ptr->zones[ ptr->quantity++ ].quantity = 0;

    return Success_Diff;
}


static node*
find_space ( zone_man* ptr )
{
    assert( ptr );

    if ( ptr->zones[ ptr->quantity - 1 ].quantity == ZONE_MAX_QUANTITY )
        if ( add_zone( ptr ) == Failure_Diff )
            return nullptr;

    return ptr->zones[ ptr->quantity - 1 ].data +
         ( ptr->zones[ ptr->quantity - 1 ].quantity++ );
}


node*
locate_elem ( diff_man* man )
{
    assert( man );

    if ( !man->status || !man->diff_mmu.stat)
    {
        printdb( "Failure: can't proceed locating" );
        man->status = false;
        return nullptr;
    }
    node* temp = find_space( &man->diff_mmu.zone );

    if ( !temp )
        man->status = false;

    return temp;
}


//--------------------Destroying----------------------
static DIFF_ERROR
free_zone ( zone_man* zone )
{
    assert( zone );

    if ( zone->zones )
    {
        for ( int i = 0; i < zone->quantity; i++ )
            free( zone->zones[ i ].data );

        free( zone->zones );
        return Success_Diff;
    }

    return Failure_Diff;
}


DIFF_ERROR
free_mmu ( diff_man* data )
{
    assert( data );

    checki( data->diff_mmu.stat || data->status, "Warning: attempt to free incorrect mmu struct" );

    checki( ( free_zone( &data->diff_mmu.zone ) == Success_Diff ), "Failure: incorrect mmu struct" );

    data->diff_mmu = {};
    return Success_Diff;
}


//------------------Some stuff-------------
node*
NewNode ( diff_man* man, int type, data_type value, node* left, node* right )
{
    assert( man );
    checkptr( ( ( type == CONST_CODE ) || ( type == VARIABLE_CODE ) || ( type == OPERATION_CODE ) ), "Error: incorrect code" );
    checkptr( man->status, "ignore_diff" );

    node* temp = locate_elem( man );
    checkptr( temp, "ignore_diff" );

    *temp = { .data = value, .left = left, .right = right, .type = type };

    return temp;
}
