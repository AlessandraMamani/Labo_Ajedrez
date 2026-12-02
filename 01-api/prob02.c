#include "chess.h"
#include "figures.h"
#include "freeFig.c"
#include <stdlib.h>

void display(void){
  char** blackSquare = reverse(whiteSquare);
  char** WhiteAndBlack = join(whiteSquare, blackSquare);
  char** fig = repeatH(WhiteAndBlack, 4);
  char** cap = reverse(fig);
  interpreter(cap);
  freeFig(cap);
  freeFig(WhiteAndBlack);
  freeFig(blackSquare);
  freeFig(fig);
}

