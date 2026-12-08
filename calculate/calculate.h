#pragma once

#include <stdlib.h>
#include "../diff_config.h"


size_t
count_order ( node* curr, size_t* quantity );

void
simplify_func ( node* top, node* curr );
