#pragma once

#include "../diff_config.h"


node*
locate_elem ( diff_man* man );

DIFF_ERROR
free_mmu ( diff_man* data );

DIFF_ERROR
init_mmu ( diff_man* data );

node*
NewNode ( diff_man* man, int type, data_type value, node* left, node* right );
