#include "../lib/h_memory.h"
#include <assert.h>
#include <stdio.h>

int main(int argc, char *argv[]) {

  printf("[ALLOCATE] requesting for %d bytes data.\n", 8160);
  char *a = malloc(8160);
  assert(a != NULL);
  printf("-----------------------------\n");

  printf("[ALLOCATE] requesting for %d bytes data.\n\n", 8000);
  char *b = malloc(8000);
  assert(b != NULL);
  printf("-----------------------------\n\n");

  printf("[ALLOCATE] requesting for %d bytes data.\n", 4064);
  char *c = malloc(4064);
  assert(c != NULL);
  printf("-----------------------------\n\n");

  printf("[DEALLOCATE] requesting to free a variable\n");
  free(a);
  printf("-----------------------------\n\n");

  printf("[DEALLOCATE] requesting to free b\n");
  free(b);
  printf("-----------------------------\n\n");

  printf("[ALLOCATE] requesting for %d bytes data.\n", 12300);
  char *d = malloc(12300);
  assert(d != NULL);
  printf("-----------------------------\n\n");

  printf("[DEALLOCATE] requesting to free c\n");
  free(c);
  printf("-----------------------------\n\n");

  printf("[DEALLOCATE] requesting to free d\n");
  free(d);
  printf("-----------------------------\n\n");

  return 0;
}
