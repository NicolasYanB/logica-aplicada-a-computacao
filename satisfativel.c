#include "satisfativel.h"

void print(node* head) {
  if (head->type == CONNECTIVE) {
    connective *conn = (connective*)(head->item);
    printf("%c ", conn->value);
    print(conn->left);
    print(conn->right);
  } else if (head->type == NEGATION) {
    negation *neg = (negation*)(head->item);
    printf("~ ");
    print(neg->argument);
  } else if (head->type == OPERAND) {
    operand *op = (operand*)(head->item);
    printf("%c:%d ", op->value, op->eval);
  }
}

int main() {
  proposition *prop = read_proposition();
  node *tree = parse(prop);
  printf("%s\n", prop->string);
  prop->variables->variables[0]->eval = 1;
  print(tree);
  return 0;
}