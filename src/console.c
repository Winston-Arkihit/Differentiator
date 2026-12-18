#include "console.h"
#include "diff.h"
#include "graphviz.h"
#include "parser.h"

#include <stdio.h>
#include <string.h>

enum { MAX_EXPRESSION_LENGTH = 511 };

Node *ReadExpression(int argc, char **argv, int *differentiable_variable_id, int *save_graphs) {
    // Leave room for the newline from fgets and the final '\0'
    char expression_input[MAX_EXPRESSION_LENGTH + 2];
    char typed_variable[16];

    const char *expression_text = NULL;
    const char *differentiable_variable = "x"; // Differentiate with respect to x by default

    *save_graphs = 0;
    // The --dot flag saves all three trees as DOT files for Graphviz
    // draw.bat runs Graphviz to convert these files to PNG images
    if (argc > 1 && strcmp(argv[1], "--dot") == 0) {
        *save_graphs = 1;
        // Skip --dot so the formula and variable are still at argv[1] and argv[2]
        argv++;
        argc--;
    }

    if (argc > 3) {
        fprintf(stderr, "Too many arguments\nUsage: differentiator [--dot] \"(2+x)/(5-y)\" [x]\n");
        return NULL;
    }

    int read_from_console = (argc < 2);
    if (read_from_console) {
        printf("Expression: ");
        if (fgets(expression_input, sizeof(expression_input), stdin) == NULL) {
            if (ferror(stdin)) {
                perror("Cannot read the expression");
            }
            else {
                fprintf(stderr, "No expression entered.\n");
            }
            return NULL;
        }
        expression_input[strcspn(expression_input, "\r\n")] = '\0'; // \r\n cuz Windows
        expression_text = expression_input;
    }
    else {
        expression_text = argv[1];
        if (argc == 3) {
            differentiable_variable = argv[2];
        }
    }

    if (strlen(expression_text) > MAX_EXPRESSION_LENGTH) {
        fprintf(stderr, "Expression is too long. Maximum: %d characters.\n", MAX_EXPRESSION_LENGTH);
        return NULL;
    }

    size_t error_position = 0;
    Node *expression_tree = ParseExpression(expression_text, &error_position);
    if (expression_tree == NULL) {
        // The parser uses (size_t)-1 for allocation failures, beyond any input position
        if (error_position == (size_t)-1) {
            fprintf(stderr, "Not enough memory to build the tree.\n");
        }
        else {
            fprintf(stderr, "Invalid expression at position %zu:\n", error_position + 1);
            fprintf(stderr, "%s\n%*s^\n", expression_text, (int)error_position, "");
        }
        return NULL;
    }

    // Ask for the variable only after the typed expression has passed validation
    if (read_from_console) {
        printf("Differentiate by (Enter = x): ");
        if (fgets(typed_variable, sizeof(typed_variable), stdin) != NULL) {
            typed_variable[strcspn(typed_variable, "\r\n")] = '\0';
            if (typed_variable[0] != '\0') {
                differentiable_variable = typed_variable;
            }
        }
        else if (ferror(stdin)) {
            perror("Cannot read the variable");
            FreeTree(expression_tree);
            return NULL;
        }
    }

    // Store the chosen letter's ID in main so Diff can compare it with each VAR node
    *differentiable_variable_id = VariableNumber(differentiable_variable[0]);
    if (strlen(differentiable_variable) != 1 || *differentiable_variable_id == 0) {
        fprintf(stderr, "Use a single letter as the variable, for example x, y, z or w.\n");
        FreeTree(expression_tree);
        return NULL;
    }
    return expression_tree;
}

int ShowDerivative(const Node *expression_tree, int differentiable_variable_id, int save_graphs) {
    printf("Expression tree: ");
    PrintTree(expression_tree);
    printf("\n");

    Node *derivative = Diff(expression_tree, differentiable_variable_id);
    if (derivative == NULL) {
        fprintf(stderr, "Cannot build the derivative tree.\n");
        return 0;
    }

    printf("d/d%c: ", VariableName(differentiable_variable_id));
    PrintTree(derivative);
    printf("\n");

    // Save the original derivative before Simplify changes its nodes
    if (save_graphs) {
        if (SaveTreeToDot(expression_tree, "output/expression.dot") == 0 ||
            SaveTreeToDot(derivative, "output/derivative.dot") == 0) {
            FreeTree(derivative);
            return 0;
        }
    }

    // Keep the returned root because Simplify can free the old one
    derivative = Simplify(derivative);
    if (derivative == NULL) {
        fprintf(stderr, "Division by zero. The expression is undefined.\n");
        return 0;
    }

    printf("Simplified: ");
    PrintTree(derivative);
    printf("\n");

    if (save_graphs && SaveTreeToDot(derivative, "output/simplified.dot") == 0) {
        FreeTree(derivative);
        return 0;
    }

    FreeTree(derivative);
    return 1;
}
