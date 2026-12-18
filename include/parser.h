#ifndef DIFFERENTIATOR_PARSER_H
#define DIFFERENTIATOR_PARSER_H

#include "tree.h"
#include <stddef.h>

// On failure, return NULL and report the zero-based error position if requested
// The special position (size_t)-1 means memory allocation failed
Node *ParseExpression(const char *expression_text, size_t *error_position);

#endif
