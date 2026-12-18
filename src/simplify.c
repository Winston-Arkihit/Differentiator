#include "diff.h"

#include <math.h>
#include <stdlib.h>

// For x + 0, keep x and free both the zero and the addition node
static Node *KeepBranch(Node *operation, Node *branch_to_keep) {
    if (branch_to_keep == operation->left) {
        FreeTree(operation->right);
    }
    else {
        FreeTree(operation->left);
    }

    free(operation);
    return branch_to_keep;
}

// Reuse the current node for the number so its address stays the same
static Node *ReplaceByNumber(Node *operation, double result) {
    FreeTree(operation->left);
    FreeTree(operation->right);
    operation->left = NULL;
    operation->right = NULL;
    operation->type = NUM;
    operation->val = result;
    return operation;
}

// Compare node contents and structure because copies have different addresses
static int SameTree(const Node *first_tree, const Node *second_tree) {
    if (first_tree->type != second_tree->type || first_tree->val != second_tree->val) {
        return 0;
    }
    if (first_tree->type != OP) {
        return 1;
    }
    if (SameTree(first_tree->left, second_tree->left) == 0) {
        return 0;
    }
    return SameTree(first_tree->right, second_tree->right);
}

Node *Simplify(Node *expression_tree) {
    if (expression_tree == NULL || expression_tree->type != OP) {
        return expression_tree;
    }

    // Simplify both children before applying a rule to their parent
    expression_tree->left = Simplify(expression_tree->left);
    expression_tree->right = Simplify(expression_tree->right);
    Node *left = expression_tree->left;
    Node *right = expression_tree->right;

    if (left == NULL || right == NULL) {
        FreeTree(expression_tree);
        return NULL;
    }

    int operation = (int)expression_tree->val;
    // ADD also has code 0, so check the node type before treating val as a number
    int left_is_zero = left->type == NUM && left->val == 0;
    int right_is_zero = right->type == NUM && right->val == 0;

    if (operation == DIV && right_is_zero) {
        FreeTree(expression_tree);
        return NULL;
    }

    if (left->type == NUM && right->type == NUM) {
        double result = 0;
        switch (operation) {
            case ADD: result = left->val + right->val; break;
            case SUB: result = left->val - right->val; break;
            case MUL: result = left->val * right->val; break;
            case DIV: result = left->val / right->val; break;
        }
        // Keep the original operation if the result is infinite or NaN
        if (isfinite(result)) {
            return ReplaceByNumber(expression_tree, result);
        }
        return expression_tree;
    }

    switch (operation) {
        case ADD:
            if (left_is_zero) {
                return KeepBranch(expression_tree, right);
            }
            if (right_is_zero) {
                return KeepBranch(expression_tree, left);
            }
            // For f + f, replace the left copy with 2 and keep the right copy as f
            if (SameTree(left, right)) {
                expression_tree->val = MUL;
                ReplaceByNumber(left, 2);
            }
            break;

        case SUB:
            if (right_is_zero) {
                return KeepBranch(expression_tree, left);
            }
            if (SameTree(left, right)) {
                return ReplaceByNumber(expression_tree, 0);
            }
            // 0 - (f * (-1)) = f
            if (left_is_zero && right->type == OP && right->val == MUL &&
                right->right->type == NUM && right->right->val == -1) {
                expression_tree->right = KeepBranch(right, right->left);
                return KeepBranch(expression_tree, expression_tree->right);
            }
            break;

        case MUL:
            if (left_is_zero || right_is_zero) {
                return ReplaceByNumber(expression_tree, 0);
            }
            if (left->type == NUM && left->val == 1) {
                return KeepBranch(expression_tree, right);
            }
            if (right->type == NUM && right->val == 1) {
                return KeepBranch(expression_tree, left);
            }
            break;

        case DIV:
            if (left_is_zero || (right->type == NUM && right->val == 1)) {
                return KeepBranch(expression_tree, left);
            }
            // g / (g * g) = 1 / g when g != 0
            if (right->type == OP && right->val == MUL &&
                SameTree(left, right->left) && SameTree(left, right->right)) {
                ReplaceByNumber(left, 1);
                expression_tree->right = KeepBranch(right, right->left);
            }
            break;
    }

    return expression_tree;
}
