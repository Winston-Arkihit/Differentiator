#include "tree.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

int VariableNumber(char variable_name) {
    variable_name = (char)tolower((unsigned char)variable_name);

    // Look up the letter by ID so both conversions use the order defined in VariableName
    for (int variable_number = 1; variable_number <= VARIABLE_COUNT; variable_number++) {
        if (VariableName(variable_number) == variable_name) {
            return variable_number;
        }
    }

    return 0; // Zero means the character is not a supported variable
}

char VariableName(int variable_number) {
    if (variable_number < 1 || variable_number > VARIABLE_COUNT) {
        return '?';
    }

    switch (variable_number) {
        case X: return 'x';
        case Y: return 'y';
        case Z: return 'z';
        case W: return 'w';
    }

    // The remaining letters run from a (5) to v (26)
    return (char)('a' + variable_number - 5);
}

Node *NewNode(enum NodeType type, double val, Node *left, Node *right) {
    // Every operation needs two operands, including an explicit Num(0) for zero
    if (type == OP && (left == NULL || right == NULL)) {
        FreeTree(left);
        FreeTree(right);
        return NULL;
    }

    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        FreeTree(left);
        FreeTree(right);
        return NULL;
    }

    new_node->type = type;
    new_node->val = val;
    new_node->left = left;
    new_node->right = right;
    return new_node;
}

Node *Num(double number) {
    return NewNode(NUM, number, NULL, NULL);
}

Node *Var(int variable_number) {
    if (variable_number < 1 || variable_number > VARIABLE_COUNT) {
        return NULL;
    }
    return NewNode(VAR, variable_number, NULL, NULL);
}

Node *Add(Node *left, Node *right) {
    return NewNode(OP, ADD, left, right);
}

Node *Sub(Node *left, Node *right) {
    return NewNode(OP, SUB, left, right);
}

Node *Mul(Node *left, Node *right) {
    return NewNode(OP, MUL, left, right);
}

Node *Div(Node *numerator, Node *denominator) {
    return NewNode(OP, DIV, numerator, denominator);
}

Node *Copy(const Node *tree_root) {
    if (tree_root == NULL) {
        return NULL;
    }

    // Copy every child so freeing one tree leaves the other intact
    Node *left_copy = Copy(tree_root->left);
    Node *right_copy = Copy(tree_root->right);
    return NewNode(tree_root->type, tree_root->val, left_copy, right_copy);
}

void FreeTree(Node *tree_root) {
    if (tree_root == NULL) {
        return;
    }

    // Free both children while their addresses are still available in the parent
    FreeTree(tree_root->left);
    FreeTree(tree_root->right);
    free(tree_root);
}

// Wrap each node in parentheses to show the tree structure
void PrintTree(const Node *tree_root) {
    if (tree_root == NULL) {
        return;
    }

    printf("(");

    switch (tree_root->type) {
        case NUM:
            printf("%.15g", tree_root->val);
            break;
        case VAR:
            printf("%c", VariableName((int)tree_root->val));
            break;
        case OP:
            PrintTree(tree_root->left);
            switch ((int)tree_root->val) {
                case ADD: printf(" + "); break;
                case SUB: printf(" - "); break;
                case MUL: printf(" * "); break;
                case DIV: printf(" / "); break;
            }
            PrintTree(tree_root->right);
            break;
    }

    printf(")");
}
