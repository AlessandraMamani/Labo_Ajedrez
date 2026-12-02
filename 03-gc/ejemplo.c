#include "chess.h"
#include "figures.h"
#include "gc.h"

void display(void){
  char** blackKnight = reverse(knight);
  interpreter(blackKnight);
  garbageCollector();
}
