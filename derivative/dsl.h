#pragma once

const float E = 2.71828182845904523536f;

#define __CR curr->right
#define __CL curr->left
#define __DR get_diff( man, curr->right, docs_needed )
#define __DL get_diff( man,  curr->left, docs_needed )
#define __KON( val ) NewNode( man, CONST_CODE, data_type{ .konst = val }, nullptr, nullptr )
#define __NEG( node ) NewNode( man, OPERATION_CODE, data_type{ .opera = '*' }, NewNode( man, CONST_CODE, data_type{ .konst = -1 }, nullptr, nullptr ), node )

#define __CONST NewNode( man, CONST_CODE, value, nullptr, nullptr )
#define __VARIA NewNode( man, CONST_CODE,     1, nullptr, nullptr )

#define __ADD( left, right ) NewNode( man, OPERATION_CODE, data_type{ .opera = '+' }, left, right )
#define __MUL( left, right ) NewNode( man, OPERATION_CODE, data_type{ .opera = '*' }, left, right )
#define __SUB( left, right ) NewNode( man, OPERATION_CODE, data_type{ .opera = '-' }, left, right )
#define __DIV( left, right ) NewNode( man, OPERATION_CODE, data_type{ .opera = '/' }, left, right )
#define __POW( left, right ) NewNode( man, OPERATION_CODE, data_type{ .opera = '^' }, left, right )
#define __LN( right ) NewNode( man, OPERATION_CODE, data_type{ .opera = 'l' }, __KON( E ),  right )
#define __SIN( left ) NewNode( man, OPERATION_CODE, data_type{ .opera = 's' },  left, nullptr )
#define __COS( left ) NewNode( man, OPERATION_CODE, data_type{ .opera = 'c' },  left, nullptr )
#define __TAN( left ) NewNode( man, OPERATION_CODE, data_type{ .opera = 't' },  left, nullptr )

#define __DDIV( left, right ) __DIV( __SUB( __MUL( get_diff( man, left, docs_needed ), right ), __MUL( left, get_diff( man, right, docs_needed ) ) ), __MUL( right, right ) )
#define __DLN( left ) __DIV( get_diff( man, left, docs_needed ), left )
