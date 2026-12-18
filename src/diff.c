#include "diff.h"

#include <stddef.h>

Node *Diff(const Node *expression_tree, int differentiable_variable_id) {
    if (expression_tree == NULL || differentiable_variable_id < 1 || differentiable_variable_id > VARIABLE_COUNT) {
        return NULL;
    }

    switch (expression_tree->type) {
        case NUM:
            return Num(0);

        case VAR: // For d/dx, x gives 1 and every other variable gives 0
            if (expression_tree->val == differentiable_variable_id) {
                return Num(1);
            }
            else {
                return Num(0);
            }

        case OP: // Continue below to differentiate both operands
            break;
    }

    const Node *left = expression_tree->left; // Original subtree f
    const Node *right = expression_tree->right; // Original subtree g

    Node *left_derivative = Diff(left, differentiable_variable_id); // f'
    Node *right_derivative = Diff(right, differentiable_variable_id); // g'

    switch ((int)expression_tree->val) { // An OP node stores its operation code in val
        case ADD:
            return Add(left_derivative, right_derivative);

        case SUB:
            return Sub(left_derivative, right_derivative);

        case MUL: {
            // (f * g)' = f' * g + f * g'
            Node *first_product = Mul(left_derivative, Copy(right));
            Node *second_product = Mul(Copy(left), right_derivative);
            return Add(first_product, second_product);
        }

        case DIV: {
            // (f / g)' = (f' * g - f * g') / (g * g)
            Node *first_product = Mul(left_derivative, Copy(right));
            Node *second_product = Mul(Copy(left), right_derivative);
            Node *numerator = Sub(first_product, second_product);
            // Each factor needs its own copy so FreeTree can free it once
            Node *denominator = Mul(Copy(right), Copy(right));
            return Div(numerator, denominator);
        }
    }

    // An unknown operation leaves both derivative trees unused
    FreeTree(left_derivative);
    FreeTree(right_derivative);
    return NULL;
}
