#include "chess.h"
#include "figures.h"
#include "freeFig.c"
#include <stdlib.h>

void display(void){
  char** blackSquare = reverse(whiteSquare);
  char** WhiteAndBlack = join(whiteSquare, blackSquare);
  char** fig = repeatH(WhiteAndBlack, 4);
  interpreter(fig);
  freeFig(WhiteAndBlack);
  freeFig(blackSquare);
  freeFig(fig);
}
