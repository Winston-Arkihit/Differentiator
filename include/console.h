#ifndef DIFFERENTIATOR_CONSOLE_H
#define DIFFERENTIATOR_CONSOLE_H

#include "tree.h"

// Read the formula and differentiation variable from the arguments or the console
Node *ReadExpression(int argc, char **argv, int *differentiable_variable_id, int *save_graphs);

// ShowDerivative frees the derivative tree and leaves the original tree to the caller
int ShowDerivative(const Node *expression_tree, int differentiable_variable_id, int save_graphs);

#endif
