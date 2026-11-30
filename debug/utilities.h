#pragma once

#include <string.h>
#include <stdio.h>

#include "log.h"


#define checki( condition, sentence ) if ( ! ( condition )  ) {\
                                           if ( strcmp( sentence, "ignore_diff" ) )\
                                               printdb( sentence );\
                                           return Failure_Diff;\
                                        }

#define checkptr( condition, sentence ) if ( !( condition )  ) {\
                                           if ( strcmp( sentence, "ignore_diff" ) )\
                                               printdb( sentence );\
                                           return nullptr;\
                                        }\

