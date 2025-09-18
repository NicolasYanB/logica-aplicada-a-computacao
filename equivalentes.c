#include "satisfativel.h"

int main() {
  printf("Escreva a primeira sentença lógica:\n");
  proposition *prop1 = read_proposition();
  printf("Escreva a segunda sentença lógica:\n");
  proposition *prop2 = read_proposition();
  node *tree1 = parse(prop1);
  node *tree2 = parse(prop2);

  variable_hash *prop1_vars = prop1->variables;
  variable_hash *prop2_vars = prop2->variables;

  // get union of both sentences variables
  // in case one have more than another or have different ones
  int nvars = prop1_vars->keys_size;
  char key_union[MAX_KEYS_SIZE];
  for (int i = 0; i < prop1_vars->keys_size; i++) {
    key_union[i] = prop1_vars->keys[i];
  }
  for (int i = 0; i < prop2_vars->keys_size; i++) {
    if (get(prop1_vars, prop2_vars->keys[i]) == NULL) {
      key_union[nvars++] = prop2_vars->keys[i];
    }
  }

  // checking combinations to see if they are equivalent
  int total = 1 << nvars;
  char key;
  int value;
  operand *prop1_var, *prop2_var;
  for (int mask = 0; mask < total; mask++) {
    for (int i = 0; i < nvars; i++) {
      key = key_union[i];
      value = (mask >> i) & 1;
      prop1_var = get(prop1_vars, key);
      prop2_var = get(prop2_vars, key);
      if (prop1_var != NULL) prop1_var->eval = value;
      if (prop2_var != NULL) prop2_var->eval = value;
    }
    if (evaluate(tree1) != evaluate(tree2)) {
      printf("Não Equivalentes!\n");
      return 0;
    }
  }
  printf("Equivalentes\n");
  return 0;
}