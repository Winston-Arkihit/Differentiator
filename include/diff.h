#ifndef DIFFERENTIATOR_DIFF_H
#define DIFFERENTIATOR_DIFF_H

#include "tree.h"

// Diff builds a separate derivative tree with respect to the variable selected by its ID
// For example, Diff(expression_tree, Y) treats x, z and w as constants
Node *Diff(const Node *expression_tree, int differentiable_variable_id);

// Simplify modifies the tree and may return a new root
// If a denominator simplifies to zero, Simplify frees the tree and returns NULL
Node *Simplify(Node *expression_tree);

#endif
