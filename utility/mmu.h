#pragma once

#include "../diff_config.h"


node*
locate_elem ( diff_man* man );
int
free_mmu ( diff_man* data );

int
init_mmu ( diff_man* data );

node*
NewNode ( diff_man* man, int type, data_type value, node* left, node* right );
