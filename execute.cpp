

#include "diff_config.h"
#include "debug/log.h"
#include "input_handle/terminal.h"



int
main ( int argc, char** argv )
{
    logger_open();

    terminal_proceed( argc, argv );

    logger_close();
    return 0;
}
