#pragma once

#include <stdlib.h>
#include "../diff_config.h"


size_t
count_order ( node* curr, size_t* quantity );

void
simplify_func ( node* top );

bool
input_func ( const node* curr, char variable, double val, double* result );

bool
calc_func( node* curr, double* result );
