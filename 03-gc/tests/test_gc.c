#include <assert.h>
#include <stdio.h>
#include "gc.h"
int main(void){
  void* a = NULL;
  void* b = NULL;
  assert(countMemoryEntries() == 0);
  memoryAlloc(&a, sizeof(int));
  *(int*)a = 3;
  registerPointerToMemory(&b, a);
  assert(a == b && *(int*)b == 3);
  assert(countMemoryEntries() == 1);
  registerPointerToMemory(&b, a);
  unregisterPointer(&a);
  garbageCollector();
  assert(!a && *(int*)b == 3);
  assert(countMemoryEntries() == 1);
  memoryAlloc(&a, sizeof(int));
  assert(countMemoryEntries() == 2);
  registerPointerToMemory(&b, a);
  garbageCollector();
  assert(countMemoryEntries() == 1 && a == b);
  unregisterPointer(&a);
  unregisterPointer(&a);
  unregisterPointer(&b);
  assert(countMemoryEntries() == 0);
  garbageCollector();
  garbageCollector();
  memoryAlloc(&a, 1);
  memoryAlloc(&a, 2);
  assert(countMemoryEntries() == 1);
  unregisterPointer(&a);
  garbageCollector();
  puts("OK: GC");
  return 0;
}
