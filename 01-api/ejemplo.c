#include "chess.h"
#include "figures.h"
#include <stdlib.h>

void display(void){
  char** blackKnight = reverse(knight);
  interpreter(blackKnight);
  for(int i = 0; blackKnight[i]; ++i) free(blackKnight[i]);
  free(blackKnight);
}
