#include "chess.h"
#include "figures.h"
#include "freeFig.c"
#include <stdlib.h>

void display(void){
  char** blackSquare = reverse(whiteSquare);
  char** WhiteAndBlack = join(whiteSquare, blackSquare);
  char** fig = repeatH(WhiteAndBlack, 4);
  char** cap = reverse(fig);
  char** revCap = reverse(cap);
  char** tab2 = up(cap, revCap);
  char** tab = repeatV(tab2, 2);
  
  interpreter(tab);

  freeFig(tab);
  freeFig(cap);
  freeFig(WhiteAndBlack);
  freeFig(blackSquare);
  freeFig(fig);
}


