#include "chess.h"
#include "figures.h"
#include "freeFig.c"
#include <stdlib.h>

void display(void){
  char** blackSquare = reverse(whiteSquare);
  char** c1 = repeatH(join(blackSquare, whiteSquare), 4);
  
  char** blackW = superImpose(rook, blackSquare);

  interpreter(blackW);
  freeFig(blackSquare);
  freeFig(fig);
  
}
