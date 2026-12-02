#include <stdio.h>
#include <stdlib.h>
#include "gc.h"

typedef struct PointerNode{
  void** slot;
  struct PointerNode* next;
} PointerNode;

typedef struct MemoryEntry{
  void* memory;
  PointerNode* pointers;
  struct MemoryEntry* next;
} MemoryEntry;

static MemoryEntry* memoryList = NULL;

static void* checkedAlloc(size_t size){
  void* p = malloc(size);
  if(!p) abort();
  return p;
}

static MemoryEntry* find(void* memory){
  for(MemoryEntry* e = memoryList; e; e = e->next)
    if(e->memory == memory) return e;
  return NULL;
}

void unregisterPointer(void** pointer){
  if(!pointer) abort();
  for(MemoryEntry* e = memoryList; e; e = e->next){
    PointerNode** p = &e->pointers;
    while(*p && (*p)->slot != pointer) p = &(*p)->next;
    if(*p){
      PointerNode* old = *p;
      *p = old->next;
      free(old);
      break;
    }
  }
  *pointer = NULL;
}

void registerPointerToMemory(void** pointer, void* memory){
  if(!pointer) abort();
  MemoryEntry* e = find(memory);
  if(!e) abort();
  unregisterPointer(pointer);
  PointerNode* p = checkedAlloc(sizeof(PointerNode));
  p->slot = pointer;
  p->next = e->pointers;
  e->pointers = p;
  *pointer = memory;
}

void memoryAlloc(void** pointer, size_t size){
  if(!pointer || !size) abort();
  MemoryEntry* e = checkedAlloc(sizeof(MemoryEntry));
  e->memory = checkedAlloc(size);
  e->pointers = NULL;
  e->next = memoryList;
  memoryList = e;
  registerPointerToMemory(pointer, e->memory);
}

void garbageCollector(void){
  MemoryEntry** p = &memoryList;
  while(*p){
    MemoryEntry* e = *p;
    if(e->pointers)
      p = &e->next;
    else{
      *p = e->next;
      free(e->memory);
      free(e);
    }
  }
}

int countMemoryEntries(void){
  int count = 0;
  for(MemoryEntry* e = memoryList; e; e = e->next)
    if(e->pointers) ++count;
  return count;
}
