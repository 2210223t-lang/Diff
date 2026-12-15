#pragma once

#include "../diff_config.h"


DIFF_ERROR
handle_diff ( diff_man* man );


node*
get_diff ( diff_man* man, node* curr, bool need_docs, char variable );
