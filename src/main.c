#include "console.h"

#include <stdlib.h>

int main(int argc, char **argv) {
    int save_graphs = 0; // Set to 1 when --dot requests Graphviz files
    int differentiable_variable_id = 0; // ID of the chosen variable, such as Y for d/dy

    // ReadExpression returns the tree and fills in both variables through their addresses
    Node *expression_tree = ReadExpression(argc, argv, &differentiable_variable_id, &save_graphs);
    if (expression_tree == NULL) {
        return EXIT_FAILURE;
    }

    int result_was_printed = ShowDerivative(expression_tree, differentiable_variable_id, save_graphs);
    FreeTree(expression_tree);

    if (result_was_printed == 0) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
