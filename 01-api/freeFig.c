#include <stdlib.h>
void freeFig(char** fig){
  for(int i = 0; fig[i]; ++i)
    free(fig[i]);
  free(fig);
}
