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
  variable_hash *vars = prop->variables;
  int nvars = vars->keys_size;
  int vals[nvars];
  int total = 1 << nvars;
  char key;
  operand* op;
  for (int mask = 0; mask < total; mask++) {
    for (int i = 0; i < nvars; i++) {
      key = vars->keys[i];
      op = get(vars, key);
      op->eval = (mask >> i) & 1;
    }
    if (evaluate(tree)) {
      printf("Satisfatível\n");
      return 0;
    }
  }
  printf("Não Satisfatível\n");
  return 0;
}