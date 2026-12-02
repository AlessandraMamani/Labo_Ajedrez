#include <stdio.h>
#include "gc.h"

static void report(void){
  fprintf(stderr, "[DEBUG] memory with references: %d\n", countMemoryEntries());
}

int main(void){
  void* owner = NULL;
  void* rows[58] = {NULL};
  memoryAlloc(&owner, 59 * sizeof(char*));
  char** fig = owner;
  for(int i = 0; i < 58; ++i){
    memoryAlloc(&rows[i], 59);
    fig[i] = rows[i];
    ((char*)rows[i])[58] = '\0';
  }
  fig[58] = NULL;
  report();
  for(int i = 0; i < 58; ++i) unregisterPointer(&rows[i]);
  report();
  void* returned = fig;
  unregisterPointer(&returned);
  report();
  /* Collect while all original slots are still alive. The diagnostic
     intentionally leaves one allocation registered at this point. */
  garbageCollector();
  /* Cleanup only for the controlled experiment. */
  unregisterPointer(&owner);
  garbageCollector();
  return 0;
}
