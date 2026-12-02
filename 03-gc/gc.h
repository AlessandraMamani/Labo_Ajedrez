#ifndef GARBAGE_COLLECTOR_H
#define GARBAGE_COLLECTOR_H
#include <stddef.h>
/* Use actual void* variables, initialized to NULL before first use.
 * Every registered slot must be unregistered before its lifetime ends.
 * Only base addresses allocated here are registrable. No cycles/tracing.
 * Do not assign directly to a registered slot. Unregister sets it to NULL.
 * countMemoryEntries counts blocks with >= 1 registered reference.
 */
void memoryAlloc(void** pointer, size_t size);
void registerPointerToMemory(void** new_pointer, void* existing_memory);
void unregisterPointer(void** pointer);
void garbageCollector(void);
int countMemoryEntries(void);
#endif
