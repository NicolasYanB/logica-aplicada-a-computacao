#ifndef LOGIC_H
#define LOGIC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define INIT_SIZE 1000 // tamanho máximo inicial da string de preposição, é aumentado dinamicamente
// constantes referentes aos valores dos conectivos e simbolos
#define OR 124
#define AND 38
#define CONSEQUENCE 62
#define EQUIVALENCE 61
#define NOT 126

// tipos de no da arvore de sintaxe criada
enum node_type {
  OPERAND,
  CONNECTIVE,
  NEGATION
};

// como C não suporta tipos dinâmicos "recursivos" foi necessário criar uma struct que suportasse qualquer um dos tipos de
// no da arvore
typedef struct Node {
  void *item;
  enum node_type type;
} node;

// Tipos de no na arvore de sintaxe:
// Conectivo
// negação
// sentença, ou átomo, aqui chamada de operando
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

#include "hash.h"

// Struct da string de preposição
typedef struct Proposition {
  char* string;
  size_t size;
  size_t max_size;
  variable_hash *variables; // hash table usada para facilitar a atribuição de valores aos átomos ou variáveis
} proposition;


node* parse_expression(proposition *prop, int *idx);
node* parse_term(proposition *prop, int *idx);

proposition* initialize_proposition() {
  proposition *prop = (proposition*)malloc(sizeof(proposition));
  prop->max_size = INIT_SIZE;
  prop->string = (char*)calloc(prop->max_size, sizeof(char));
  prop->size = 0;
  prop->variables = init_hash();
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

operand* create_operand(char value) {
  operand *o = (operand*)malloc(sizeof(operand));
  o->value = value;
  o->eval = false;
  if (value == '1') {
    o->eval = true;
  }
  return o;
}

connective* create_connective(char value, node *left, node *right) {
  connective *conn = (connective*)malloc(sizeof(connective));
  conn->value = value;
  conn->left = left;
  conn->right = right;
  return conn;
}

negation* create_negation(node* exp) {
  negation *neg = (negation*)malloc(sizeof(negation));
  neg->argument = exp;
  return neg;
}

node* create_node(void *item, enum node_type type) {
  node *new_node = (node*)malloc(sizeof(node));
  new_node->item = item;
  new_node->type = type;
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
  char connective_value;
  while (true) {
    if (is_connective(token)) {
      connective_value = token;
      (*idx)++;
      node* term_b = parse_term(prop, idx);
      connective *conn = create_connective(connective_value, term_a, term_b);
      term_a = create_node(conn, CONNECTIVE);
      token = prop->string[*idx];
    } else {
      return term_a;
    }
  }
}

node* parse_term(proposition *prop, int *idx) {
  char token = prop->string[*idx];
  if ((token >= 65 && token <= 90) || (token >= 97 && token <= 122) || token == '1' || token == '0') {
    operand *op = get(prop->variables, token);
    if (op == NULL) {
      op = create_operand(token);
      put(prop->variables, token, op);
    }
    node *new_node = create_node(op, OPERAND);
    (*idx)++;
    return new_node;
  } else if (token == '(') {
    return parse_expression(prop, idx);
  } else  if (token == NOT) {
    (*idx)++;
    node *term = parse_term(prop, idx);
    negation *neg = create_negation(term);
    return create_node(neg, NEGATION);
  } else {
    return NULL;
  }
}

int evaluate(node *head) {
  if (head->type == OPERAND) {
    operand *op = (operand*)(head->item);
    return op->eval;
  } else if (head->type == NEGATION) {
    negation *neg = (negation*)(head->item);
    return !evaluate(neg->argument);
  } else if (head->type == CONNECTIVE) {
    connective *conn = (connective*)(head->item);
    int left_eval = evaluate(conn->left);
    int right_eval = evaluate(conn->right);
    switch (conn->value) {
      case OR:
        return (left_eval || right_eval);
        break;
      case AND:
        return (left_eval && right_eval);
        break;
      case CONSEQUENCE:
        return (!left_eval || right_eval);
        break;
      case EQUIVALENCE:
        return ((left_eval && right_eval) || (!left_eval && !right_eval));
        break;
      default:
        return -1;
    }
  }
}

#endif