#ifndef DIFFERENTIATOR_TREE_H
#define DIFFERENTIATOR_TREE_H

enum NodeType {
    NUM,
    VAR,
    OP
};

enum Operation {
    ADD,
    SUB,
    MUL,
    DIV
};

// These numbers identify letters in the tree, so X stays 1 even when x equals 3
enum Variable {
    X = 1,
    Y = 2,
    Z = 3,
    W = 4,
    VARIABLE_COUNT = 26
};

typedef struct Node {
    enum NodeType type;
    double val; // Number for NUM, variable ID for VAR, operation code for OP
    struct Node *left; // First operand, or NULL for a leaf
    struct Node *right; // Second operand, or NULL for a leaf
} Node;

int VariableNumber(char variable_name);
char VariableName(int variable_number);

// Each child belongs to exactly one parent
// NewNode takes ownership of both subtrees and frees them on failure
Node *NewNode(enum NodeType type, double val, Node *left, Node *right);
Node *Num(double number);
Node *Var(int variable_number);

// These functions build operation nodes and leave the operands unevaluated
Node *Add(Node *left, Node *right);
Node *Sub(Node *left, Node *right);
Node *Mul(Node *left, Node *right);
Node *Div(Node *numerator, Node *denominator);

Node *Copy(const Node *tree_root);
void FreeTree(Node *tree_root);
void PrintTree(const Node *tree_root);

#endif
