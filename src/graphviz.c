#include "graphviz.h"

#include <stdio.h>

static void WriteTreeNode(FILE *dot_file, const Node *current_node, int *next_node_number) {
    // All recursive calls share one counter so each graph node gets a unique number
    int current_node_number = *next_node_number;
    (*next_node_number)++;

    fprintf(dot_file, "    node%d ", current_node_number);
    if (current_node->type == NUM) {
        fprintf(dot_file, "[label=\"NUM: %.15g\", fillcolor=\"#ffedc8\"];\n", current_node->val);
    }
    else if (current_node->type == VAR) {
        // In x + x, both leaves have variable ID 1 but different graph node numbers
        int node_variable_id = (int)current_node->val;
        char node_variable_name = VariableName(node_variable_id);
        fprintf(dot_file, "[label=\"VAR: %c (%d)\", fillcolor=\"#cef2df\"];\n",
                node_variable_name, node_variable_id);
    }
    else {
        const char *operation_name = "UNKNOWN";
        switch ((int)current_node->val) {
            case ADD: operation_name = "ADD"; break;
            case SUB: operation_name = "SUB"; break;
            case MUL: operation_name = "MUL"; break;
            case DIV: operation_name = "DIV"; break;
        }
        fprintf(dot_file, "[label=\"OP: %s\", fillcolor=\"#d8e8ff\"];\n", operation_name);
    }

    // Number the entire left subtree before assigning the right child's ID
    if (current_node->left != NULL) {
        fprintf(dot_file, "    node%d -> node%d [label=\"L\"];\n",
                current_node_number, *next_node_number);
        WriteTreeNode(dot_file, current_node->left, next_node_number);
    }
    if (current_node->right != NULL) {
        fprintf(dot_file, "    node%d -> node%d [label=\"R\"];\n",
                current_node_number, *next_node_number);
        WriteTreeNode(dot_file, current_node->right, next_node_number);
    }
}

int SaveTreeToDot(const Node *tree_root, const char *dot_filename) {
    if (tree_root == NULL || dot_filename == NULL) {
        return 0;
    }

    FILE *dot_file = fopen(dot_filename, "w");
    if (dot_file == NULL) {
        perror(dot_filename);
        return 0;
    }

    fprintf(dot_file, "digraph Expression {\n");
    fprintf(dot_file, "    graph [ordering=out, pad=0.25, nodesep=0.35];\n");
    fprintf(dot_file, "    node [shape=box, style=\"rounded,filled\", fontname=\"Arial\", "
                      "fontcolor=\"#172e42\", color=\"#60758b\", margin=\"0.16,0.10\"];\n");
    fprintf(dot_file, "    edge [fontname=\"Arial\", fontsize=11, fontcolor=\"#405b74\", "
                      "color=\"#60758b\", arrowsize=0.7];\n");

    int next_node_number = 1;
    WriteTreeNode(dot_file, tree_root, &next_node_number);
    fprintf(dot_file, "}\n");

    if (ferror(dot_file)) {
        fprintf(stderr, "Cannot write to %s\n", dot_filename);
        fclose(dot_file);
        return 0;
    }
    if (fclose(dot_file) != 0) {
        perror(dot_filename);
        return 0;
    }
    return 1;
}
