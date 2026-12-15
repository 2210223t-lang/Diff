#include <limits.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

#include "../diff_config.h"
#include "../debug/utilities.h"
#include "docs_utility.h"
#include "../calculate/calculate.h"


static FILE* docs_out = 0;
static char  docs_path[ PATH_MAX ] = "docs/docs.tex";
static size_t steps_count = 1;

static char start_file[ PATH_MAX ] = "docs/start.txt";

static const size_t   max_phrase = 200;
static const size_t count_phrase =   8;
static char phrases_stable[ count_phrase ][ max_phrase ] = {//TODO add more phrases
    "This could be trivially solved with the great theorem of the linear evidence.\\footnote{ This theorem will be proved later }\n\n",
    "I don't wanna spend my time on this shit.\n\n",
    "This is a tabular derivative, you can check it in your studentbook.\n\n",
    "So this would be an exercise to solve on your own, i'll just write an answer.\n\n",
    "This step is quite obvious.\\footnote{ All that is obvious to a lector should be obvious to students too, cause' it was included in studying program. }\n\n",
    "It would be about.\n\n",
    "So now we should take this derivative.\n\n",
    "This episode we should especially pay enough attention.\n\n",
};


void
printdoc ( const char* text, ... );


static void
paint_func_gnu ( diff_man* man)
{

    FILE* stream = fopen( "docs/plot.gp", "w" );
    if ( !stream )
        return;

    fprintf( stream, "set terminal pngcairo size 1200,800\n"
                     "set output \"docs/cosmology.png\"\n\n"
                     "set xrange [0.5:1.5]\n"
                     "set yrange [-2:2]\n"
                     "set grid\n"
                     "set xlabel \"x\"\n"
                     "set ylabel \"y\"\n\n"

                     "f(x) = " );
    print_func_gnu( stream, man->func.top );
    fprintf( stream, "\ntaylor(x) = " );
    print_func_gnu( stream, man->deri.top );
    fprintf( stream, "\ntangent(x) = " );
    print_func_gnu( stream, man->tayl.top );//FIXME add tangent mb

    fprintf( stream, "\nplot f(x) with lines title \"Function\", "
                     "taylor(x) with lines title \"Taylor\", "
                     "tangent(x) with lines title \"Tangent\"\n"
                     "unset output\n" );

    fclose( stream );

    system( "gnuplot docs/plot.gp" );
    printdoc( "\\includegraphics[width=\\linewidth]{cosmology.png}" );
}


static uint64_t
determine_speech( void )
{
    uint64_t res = rand();
    return res % count_phrase;
}


static size_t
Getsize( int fd )
{
    struct stat buf = {};
    fstat( fd, &buf );

    return buf.st_size;
}


static DIFF_ERROR
print_file ( const char* filename )
{
    int fd = open( filename, O_RDONLY );
    checki( ( fd != -1 ) , "Error: can't open docs file" );

    char* data = ( char* ) mmap( NULL, Getsize( fd ), PROT_READ, MAP_PRIVATE, fd, 0 );
    checki( ( data != MAP_FAILED ), "Error: can't mmap docs file." );

    fwrite( data, 1, Getsize( fd ), docs_out );

    munmap( data, Getsize( fd ) );
    close( fd );
    return Success_Diff;
}


void
printdoc ( const char* text, ... )
{
    assert( text );

    va_list args;
    va_start( args, text );

    vfprintf( docs_out, text, args );
    va_end( args );
}


static void
print_theorem ( size_t depth )
{
    size_t res = rand();

    if ( depth <= 5 )
    {
        printdoc( "It's also a Great Theorem o linear evidence.\\footnote{ To gain better understanding of this theorem, reread all example of usage the great theorem in this article. }\n\n" );
        return;
    }
    switch( res % 5 )
    {
        case 0:
            printdoc( "Using the great theorem of the linear evidence makes solution obvious."
                      "\\footnote{ Prove of this theorem you will find at the end of the article }\n\n" );
            break;
        case 1:
            printdoc( "For somebody it may seem complicated, but also we can use the Great theorem of linear evidence."
                      "\\footnote{ Check prove in the end }\n\n" );
            break;

        case 2:
            printdoc( "Just 3 words: Great Theorem of Evidence.\n" );
            break;

        case 3:
            printdoc( "It's just obvious."
                      "\\footnote{ All that obvious to a lector must be obvious to a student, cause it was in your major course"
                      "or can be easily solved with the Great Theorem of Evidence }" );
            break;

        case 4:
            printdoc( "Also using the well-known theorem simplify this task\n" );
            break;

        default:
            printlg( "Incorrect switch work %s:%d", __FILE__, __LINE__ );
            abort();
    }
}


DIFF_ERROR
start_gener ( bool do_proceed, node* top )
{
    if ( !do_proceed )
        return Success_Diff;

    docs_out = fopen( docs_path, "w" );
    checki( docs_out, "Error: can't open docs file" );

    fprintf( docs_out, "\\documentclass[12pt]{article}\n"
                       "\\usepackage{amsmath}\n"
                       "\\usepackage{hyperref}\n\n"
                       "\\usepackage{graphicx}\n"
                       "\\begin{document}\n"
                       "\\newcommand{\\CosmicFunction}{" );

    print_function( top );

    checki( ( print_file( start_file ) == Success_Diff ), "ignore_diff" );

    srand( time( NULL ) );

    return Success_Diff;
}





static void
generate_pic ( diff_man* man )
{
    assert( man );


    printdoc( "\\begin{figure}[ht]\n"
              "\\centering\n"
              "\\includegraphics[width=\\linewidth]{docs/cosmology.png}\n"
              "\\caption{The function, its tangent, and its second-order Taylor approximation.}\n"
              "\\end{figure}\n\n" );
}


bool
generate_docs ( bool do_proceed, node* before )
{
    if ( !do_proceed )
        return false;

    printdoc( "\\subsection{ Step: %d }\n", steps_count++ );

    short phrase = determine_speech( );

    printdoc( "\\(" );//TODO add different descriptions
    print_function( before );
    printdoc( "\\).\n" );


    if ( phrase == 0 )
        print_theorem( before->order );
    else
        printdoc( phrases_stable[ phrase ] );

    return ( phrase <= 4 )? false : true;
}


void
exit_gener ( diff_man* man, bool do_proceed )
{

    if ( !do_proceed )
        return;

    simplify_func( man->deri.top );

    printdoc( "\\subsection{ Result }The result function is: \\(" );
    print_function( man->deri.top );
    printdoc( "\\)\n\n" );

    print_file( "docs/middle.txt" );
    paint_func_gnu( man );

    print_file( "docs/end.txt" );

    printdoc( "\\end{document}" );

    fclose( docs_out );
    docs_out = 0;

    system( "tectonic docs/docs.tex" );
    system( "open docs/docs.pdf" );
}
