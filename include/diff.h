#ifndef DIFFERENTIATOR_DIFF_H
#define DIFFERENTIATOR_DIFF_H

#include "tree.h"

Node *Diff(const Node *expression_tree, int differentiable_variable_id);

// Simplify modifies the tree and may return a new root
Node *Simplify(Node *expression_tree);

#endif
