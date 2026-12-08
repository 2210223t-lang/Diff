#pragma once

#include "../diff_config.h"


void
printdoc ( const char* text, ... );

int
start_gener ( bool do_proceed, node* top );

bool
generate_docs ( bool do_proceed, node* before );

void
exit_gener ( diff_man* man, bool do_proceed );
