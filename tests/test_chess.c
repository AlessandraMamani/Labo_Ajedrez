#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "chess.h"

static void check(char** got, const char* const expected[]){
  size_t i = 0;
  for(; expected[i]; ++i){
    assert(got[i]);
    assert(strcmp(got[i], expected[i]) == 0);
  }
  assert(!got[i]);
  for(i = 0; got[i]; ++i) free(got[i]);
  free(got);

}
int main(void){
  char* a[] = {"abc", "def", NULL};
  char* b[] = {"123", "456", NULL};
  char* colors[] = {"_=.@# ", NULL};
  char* overlay[] = {" x ", "y z", NULL};
  check(reverse(colors), (const char*[]){"=_@.# ", NULL});
  check(join(a,b), (const char*[]){"abc123", "def456", NULL});
  check(up(a,b), (const char*[]){"abc", "def", "123", "456", NULL});
  check(repeatH(a,2), (const char*[]){"abcabc", "defdef", NULL});
  check(repeatV(a,2), (const char*[]){"abc", "def", "abc", "def", NULL});
  check(superImpose(overlay,a), (const char*[]){"axc", "yez", NULL});
  check(flipV(a), (const char*[]){"def", "abc", NULL});
  check(flipH(a), (const char*[]){"cba", "fed", NULL});
  check(rotateR(a), (const char*[]){"da", "eb", "fc", NULL});
  check(rotateL(a), (const char*[]){"cf", "be", "ad", NULL});
  char** copy = repeatH(a,1);
  assert(copy != a && copy[0] != a[0]);
  copy[0][0] = 'X';
  assert(strcmp(a[0], "abc") == 0);
  check(copy, (const char*[]){"Xbc", "def", NULL});
  char* single[] = {"a", NULL};
  check(rotateR(single), (const char*[]){"a", NULL});
  puts("OK: chess API");
  return 0;
}
