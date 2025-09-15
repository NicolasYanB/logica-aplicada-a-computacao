#ifndef LOGIC_H
#define LOGIC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define INIT_SIZE 1000
#define INIT_VARIABLE 5
#define ALPHABET_SIZE 52 // maiusculas e minusculas
#define OR 124
#define AND 38
#define CONSEQUENCE 62
#define EQUIVALENCE 61
#define NOT 126

enum node_type {
  OPERAND,
  CONNECTIVE,
  NEGATION
};

typedef struct Node {
  void *item;
  enum node_type type;
} node;

typedef struct Connective {
  char value;
  node *left;
  node *right;
} connective;

typedef struct Negation {
  node* argument;
} negation;

typedef struct Operand {
  char value;
  bool eval;
} operand;

typedef struct VariableArray {
  operand** variables;
  int size;
  int max_size;
  operand** duplicate_map[ALPHABET_SIZE];
} variableArray;

typedef struct Proposition {
  char* string;
  size_t size;
  size_t max_size;
  variableArray *variables;
} proposition;

node* parse_expression(proposition *prop, int *idx);
node* parse_term(proposition *prop, int *idx);

proposition* initialize_proposition() {
  proposition *prop = (proposition*)malloc(sizeof(proposition));
  prop->max_size = INIT_SIZE;
  prop->string = (char*)calloc(prop->max_size, sizeof(char));
  prop->size = 0;
  prop->variables = (variableArray*)malloc(sizeof(variableArray));
  prop->variables->max_size = INIT_VARIABLE;
  prop->variables->size == 0;
  prop->variables->variables = (operand**)calloc(INIT_VARIABLE, sizeof(operand*));
  for (int i = 0; i < ALPHABET_SIZE; i++) prop->variables->duplicate_map[i] = false;
  return prop;
}

void add_char(proposition *prop, char c) {
  prop->string[prop->size] = c;
  prop->size++;
  if (prop->size > prop->max_size*0.9) {
      size_t new_size = prop->size + ( prop->size / 2 );
      prop->string = (char*)realloc(prop->string, new_size);
      prop->max_size = new_size;
  }
  prop->string[prop->size] = '\0';
}

bool variable_exists(proposition *prop, char value) {
    int idx;
    if(value-'A' > 25) {
      idx = value-'a'+25;
    } else {
      idx = value-'A';
    }
    return prop->variables->duplicate_map[idx];
}

void add_variable(proposition *prop, operand *variable) {
  variableArray *variables = prop->variables;
  char value = variable->value;
  int idx;
  if(value-'A' > 25) {
    idx = value-'a'+25;
  } else {
    idx = value-'A';
  }
  if (variables->duplicate_map[idx] == true) return;
  variables->variables[variables->size++] = variable;
  variables->duplicate_map[idx] = true;
  if (variables->size == variables->max_size) {
    size_t new_size = variables->max_size + INIT_SIZE;
    variables->variables = (operand**)realloc(variables->variables, new_size);
    variables->max_size = new_size;
  }
}

proposition* read_proposition() {
  char c;
  proposition *new_prop = initialize_proposition();
  do {
    c = getchar();
    if (c == ' ' || c == '\n') continue;
    add_char(new_prop, c);
  } while (c != '\n');
  return new_prop;
}

node* create_operand(char value) {
  operand *o = (operand*)malloc(sizeof(operand));
  o->value = value;
  o->eval = false;
  if (value == '1') {
    o->eval = true;
  }
  node *new_node = (node*)malloc(sizeof(node));
  new_node->item = o;
  new_node->type = OPERAND;
  return new_node;
}

node* create_connective(char value, node *left, node *right) {
  connective *conn = (connective*)malloc(sizeof(connective));
  conn->value = value;
  conn->left = left;
  conn->right = right;
  node *new_node = (node*)malloc(sizeof(node));
  new_node->item = conn;
  new_node->type = CONNECTIVE;
  return new_node;
}

node* create_negation(node* exp) {
  negation *neg = (negation*)malloc(sizeof(negation));
  neg->argument = exp;
  node *new_node = (node*)malloc(sizeof(node));
  new_node->item = neg;
  new_node->type = NEGATION;
  return new_node;
}


bool is_connective(char c) {
  return (c == OR || c == AND  || c == CONSEQUENCE || c == EQUIVALENCE);
}

node *parse(proposition *prop) {
  int idx = 0;
  return parse_expression(prop, &idx);
}

node* parse_expression(proposition *prop, int *idx) {
  char token = prop->string[*idx];
  node* term_a;
  if (token == '(') {
    (*idx)++;
    term_a = parse_expression(prop, idx);
    if (prop->string[*idx] != ')') return NULL;
    (*idx)++;
  } else {
    term_a = parse_term(prop, idx);
  }
  token = prop->string[*idx];
  char connective;
  while (true) {
    if (is_connective(token)) {
      connective = token;
      (*idx)++;
      node* term_b = parse_term(prop, idx);
      term_a = create_connective(connective, term_a, term_b);
      token = prop->string[*idx];
    } else {
      return term_a;
    }
  }
}

node* parse_term(proposition *prop, int *idx) {
  char token = prop->string[*idx];
  if ((token >= 65 && token <= 90) || (token >= 97 && token <= 122) || token == '1' || token == '0') {
    node *new_node = create_operand(token);
    add_variable(prop, (operand*)new_node->item);
    (*idx)++;
    return new_node;
  } else if (token == '(') {
    return parse_expression(prop, idx);
  } else  if (token == NOT) {
    (*idx)++;
    node *term = parse_expression(prop, idx);
    return create_negation(term);
  } else {
    return NULL;
  }
}

#endif