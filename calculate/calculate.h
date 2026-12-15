#pragma once

#include <stdlib.h>
#include "../diff_config.h"


size_t
count_order ( node* curr, size_t* quantity );

void
simplify_func ( node* top );

void
input_func ( node* curr, char variable, float val );

bool
calc_func( node* curr, double* result );
