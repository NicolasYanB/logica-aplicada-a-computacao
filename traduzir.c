#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

// Se eu estudar, entao nao serei reprovado em logica.

#define MAX_INPUT_SIZE 1000

#define OR "ou"
#define AND "e"
#define THEN "entao"
#define EQUIVALENCE "se e somente se"
#define NEGATION "nao"

int used = 0;
const char *names = "mnopqrstuvwxyz";

void shift(char text[], int pos) {
  int size = strlen(text);
  for (int i = pos+1; i < size; i++) {
    text[i-1] = text[i];
  }
  text[size-1] = '\0';
}

int is_connective(char *text) {
  if (text == NULL) return 0;
  if (strcmp(text, OR) == 0) return 1;
  if (strcmp(text, AND) == 0) return 1;
  if (strcmp(text, THEN) == 0) return 1;
  if (strcmp(text, EQUIVALENCE) == 0) return 1;
  return 0;
}

int is_negation(char *text) {
  return (strcmp(text, NEGATION) == 0);
}

char* translate_sentence(char *str, char *delimiter, char result[2]) {
  str = strtok(NULL, delimiter);
  int have_not = 0;
  while (!is_connective(str) && str != NULL) {
    if (is_negation(str)) have_not = 1;
    str = strtok(NULL, delimiter);
  }
  if (have_not) {
    result[0] = '~';
    result[1] = names[used++];
  } else {
    result[0] = names[used++];
    result[1] = '\0';
  }
  return str;
}

char* translate_connective(char *text) {
  if (strcmp(text, OR) == 0) return "|";
  if (strcmp(text, AND) == 0) return "&";
  if (strcmp(text, THEN) == 0) return "->";
  if (strcmp(text, EQUIVALENCE) == 0) return "<->";
  if (strcmp(text, NEGATION) == 0) return "~";
  return NULL;
}

void translate(char *str, char* delimiter, char* result) {
  char token[2];
  while (str != NULL) {
    if (strcmp(str, "se") == 0) {
      str = strtok(NULL, delimiter);
    } else if (!is_connective(str)) {
      if (is_negation(str)) {
        strcat(result, "~");
        str = strtok(NULL, delimiter);
        continue;
      }
      str = translate_sentence(str, delimiter, token);
      int size = strlen(result);
      strcat(result, token);
      strcat(result, " ");
    } else {
      char *connective = translate_connective(str);
      strcat(result, connective);
      if (strcmp(connective, "~") != 0) strcat(result, " ");
      str = strtok(NULL, delimiter);
    }
  }
}

int main() {
  char input[MAX_INPUT_SIZE];
  fgets(input, MAX_INPUT_SIZE, stdin);
  int i = 0;
  // normaliza string
  while (i < strlen(input)) {
    if (!isalpha(input[i]) && input[i] != ' ') {
      shift(input, i);
    } else {
      input[i] = tolower(input[i]);
      i++;
    }
  }
  
  int size = strlen(input);
  printf("%s\n", input);

  char *word = strtok(input, " ");
  char result[MAX_INPUT_SIZE] = "";
  translate(word, " ", result);
  printf("%s\n", result);
  return 0;
}