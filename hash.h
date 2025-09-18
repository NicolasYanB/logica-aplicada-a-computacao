#ifndef HASH_H
#define HASH_H

#include "satisfativel.h"

// hash table usado para atribuir rapidamente valores as variáveis presentes na arvore
// muito útil quando existe repetição de variável

#define MAX_KEYS_SIZE 52

typedef char key;

typedef struct VariableHash {
  key keys[MAX_KEYS_SIZE];
  operand* array[MAX_KEYS_SIZE];
  int keys_size;
} variable_hash;

variable_hash* init_hash() {
  variable_hash *hash = (variable_hash*)malloc(sizeof(variable_hash));
  hash->keys_size = 0;
  for (int i = 0; i < MAX_KEYS_SIZE; i++) hash->array[i] = NULL;
  return hash;
}

int hash_function(key k) {
  int idx;
  if (k-'A' > 25) {
    idx = k-'a'+26;
  } else {
    idx = k-'A';
  }
  return idx;
}

void put(variable_hash *vars, key k, operand* value) {
  int idx = hash_function(k);
  if (vars->array[idx] != NULL) return;
  vars->array[idx] = value;
  vars->keys[vars->keys_size++] = k;
}

operand* get(variable_hash *vars, key k) {
  int idx = hash_function(k);
  return vars->array[idx];
}

#endif