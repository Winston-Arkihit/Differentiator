#include "parser.h"

#include <ctype.h>
#include <errno.h>
#include <stdlib.h>

// All parsing functions share the same input string and position
typedef struct Parser {
    const char *expression_text;
    size_t position; // Index of the next character to read, starting at zero
} Parser;

// ParseFactor needs ParseSum to read a complete expression inside parentheses
static Node *ParseSum(Parser *parser);

static void SkipSpaces(Parser *parser) {
    while (isspace((unsigned char)parser->expression_text[parser->position])) {
        parser->position++;
    }
}

static Node *ParseNumber(Parser *parser) {
    const char *number_start = parser->expression_text + parser->position;
    // strtod sets number_end to the first character after the number
    char *number_end = NULL;
    // Clear any previous error before checking whether the number fits in a double
    errno = 0;
    double number = strtod(number_start, &number_end);
    if (number_end == number_start || errno == ERANGE) {
        return NULL;
    }
    // Reject hexadecimal numbers such as 0x10 even though strtod accepts them
    if (number_start[0] == '0' && (number_start[1] == 'x' || number_start[1] == 'X')) {
        parser->position++;
        return NULL;
    }

    // The distance between these pointers is the number of characters read
    parser->position += (size_t)(number_end - number_start);
    Node *number_node = Num(number);
    if (number_node == NULL) {
        parser->position = (size_t)-1;
    }
    return number_node;
}

// Read a number, variable or parenthesized expression with an optional sign
static Node *ParseFactor(Parser *parser) {
    SkipSpaces(parser);
    char current_symbol = parser->expression_text[parser->position];

    if (current_symbol == '+' || current_symbol == '-') {
        parser->position++;
        // The sign applies to the whole next factor, as in -(x + 1)
        Node *operand = ParseFactor(parser);
        if (operand == NULL || current_symbol == '+') {
            return operand;
        }

        if (operand->type == NUM) {
            operand->val = -operand->val;
            return operand;
        }

        // Represent -x as 0 - x because every operation needs two operands
        Node *negative_expression = Sub(Num(0), operand);
        if (negative_expression == NULL) {
            parser->position = (size_t)-1;
        }
        return negative_expression;
    }

    if (current_symbol == '(') {
        parser->position++;
        Node *inside_brackets = ParseSum(parser);
        if (inside_brackets == NULL) {
            return NULL;
        }

        SkipSpaces(parser);
        if (parser->expression_text[parser->position] != ')') {
            FreeTree(inside_brackets);
            return NULL;
        }
        parser->position++;
        return inside_brackets;
    }

    if (isdigit((unsigned char)current_symbol) || current_symbol == '.') {
        return ParseNumber(parser);
    }

    // This ID belongs to the letter at the current position in the formula
    int current_variable_id = VariableNumber(current_symbol);
    if (current_variable_id == 0) {
        return NULL;
    }

    parser->position++;
    Node *variable_node = Var(current_variable_id);
    if (variable_node == NULL) {
        parser->position = (size_t)-1;
    }
    return variable_node;
}

// Group products and quotients from left to right before handling sums
static Node *ParseProduct(Parser *parser) {
    Node *left_operand = ParseFactor(parser);
    if (left_operand == NULL) {
        return NULL;
    }

    SkipSpaces(parser);
    char operation = parser->expression_text[parser->position];
    while (operation == '*' || operation == '/') {
        parser->position++;
        Node *right_operand = ParseFactor(parser);
        if (right_operand == NULL) {
            FreeTree(left_operand);
            return NULL;
        }

        // In x / y / z, the first quotient x / y becomes the next left operand
        if (operation == '*') {
            left_operand = Mul(left_operand, right_operand);
        }
        else {
            left_operand = Div(left_operand, right_operand);
        }
        if (left_operand == NULL) {
            parser->position = (size_t)-1;
            return NULL;
        }

        SkipSpaces(parser);
        operation = parser->expression_text[parser->position];
    }
    return left_operand;
}

// In 2 + x * y, ParseProduct builds the entire right subtree x * y
static Node *ParseSum(Parser *parser) {
    Node *left_operand = ParseProduct(parser);
    if (left_operand == NULL) {
        return NULL;
    }

    SkipSpaces(parser);
    char operation = parser->expression_text[parser->position];
    while (operation == '+' || operation == '-') {
        parser->position++;
        Node *right_operand = ParseProduct(parser);
        if (right_operand == NULL) {
            FreeTree(left_operand);
            return NULL;
        }

        if (operation == '+') {
            left_operand = Add(left_operand, right_operand);
        }
        else {
            left_operand = Sub(left_operand, right_operand);
        }
        if (left_operand == NULL) {
            parser->position = (size_t)-1;
            return NULL;
        }

        SkipSpaces(parser);
        operation = parser->expression_text[parser->position];
    }
    return left_operand;
}

Node *ParseExpression(const char *expression_text, size_t *error_position) {
    if (error_position != NULL) {
        *error_position = 0;
    }
    if (expression_text == NULL) {
        return NULL;
    }

    Parser parser = {expression_text, 0};
    Node *expression_tree = ParseSum(&parser);

    // Reject leftover characters after a valid expression
    if (expression_tree != NULL && expression_text[parser.position] != '\0') {
        FreeTree(expression_tree);
        expression_tree = NULL;
    }
    if (expression_tree == NULL && error_position != NULL) {
        // A position of (size_t)-1 tells the caller that memory allocation failed
        *error_position = parser.position;
    }
    return expression_tree;
}
