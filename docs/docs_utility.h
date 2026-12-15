#pragma once

#include <stdio.h>

#include "../diff_config.h"


/**
 * @brief determines sequence of printing
 *
 * @return True on first printing 1st operand, false otherwise
 */
bool
func_seq ( node* curr );

DIFF_ERROR
print_function ( node* curr );

DIFF_ERROR
print_func_gnu ( FILE* stream, const node* curr );
