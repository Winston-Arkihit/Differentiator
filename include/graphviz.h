#ifndef DIFFERENTIATOR_GRAPHVIZ_H
#define DIFFERENTIATOR_GRAPHVIZ_H

#include "tree.h"

// Write a DOT file for draw.bat to convert into a PNG with Graphviz
int SaveTreeToDot(const Node *tree_root, const char *dot_filename);

#endif
