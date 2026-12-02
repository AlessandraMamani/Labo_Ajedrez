#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chess.h"
static int calls;
void interpreter(char** fig){
  ++calls;
  size_t h = 0, w = strlen(fig[0]);
  while(fig[h]){
    if(strlen(fig[h]) != w) abort();
    ++h;
  }
  printf("%zux%zu\n", w, h);
  const char* file = getenv("CHESS_PPM");
  if(!file) return;
  FILE* f = fopen(file, "wb");
  if(!f) abort();
  fprintf(f, "P6\n%zu %zu\n255\n", w, h);
  for(size_t i = 0; i < h; ++i)
    for(size_t j = 0; j < w; ++j){
      unsigned char rgb[3] = {0,255,0};
      switch(fig[i][j]){
        case '_': case '.': rgb[0]=rgb[1]=rgb[2]=255; break;
        case '=': rgb[0]=rgb[1]=rgb[2]=128; break;
        case '#': rgb[0]=rgb[1]=rgb[2]=51; break;
        case '@': rgb[0]=rgb[1]=rgb[2]=0; break;
      }
      if(fwrite(rgb, 1, 3, f) != 3) abort();
    }
  fclose(f);
}
int main(void){
  display();
  if(calls != 1) abort();
  display();
  if(calls != 2) abort();
  return 0;
}
