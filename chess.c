#include <stdlib.h>
#include <assert.h>
#include "chess.h"

char invert(char c){
  char i;
  switch(c){
    case '#' : i = '='; break;
    case '=' : i = '#'; break;
    case '_' : i = '@'; break;
    case '@' : i = '_'; break;
    case '.' : i = ':'; break;
    case ':' : i = '.'; break;
    default: i = c; break;
  }
  return i;
}

int dimension(size_t* width, size_t* height, char** fig){
  assert(fig);
  assert(fig[0]);
  
  *width = 0;
  while(fig[0][*width]) (*width)++;
  
  *height = 0;
  while(fig[*height]){
    size_t w = 0;
    while(fig[*height][w]) w++;
    if(w != *width) return 0;
    (*height)++;
  }
  return 1;
}

char** allocFig(const size_t width, const size_t height){
  char** ans = malloc(sizeof((char *) * (height + 1)));
  if(!ans) return 0;

  for(size_t i = 0; i < height; ++i){
    ans[i] = malloc(sizeof(char) * (width + 1));
    if(!ans[i]){
      for(size_t j = 0; j < i; ++j){
        free(ans[j]);
      }
      free(ans);
      return NULL;
    }
    ans[height] = NULL;
    return ans;
}

char** reverse(char** fig){
  size_t width, height;
  if(!dimension(&width, &height, fig))
    return NULL; 
  
  char** ans = allocFig(width, height);
  if(!ans) return NULL;

  for(size_t f = 0; f < height; ++f){ 
    for(size_t c = 0; c < width; ++c) 
      ans[f][c] = invert(fig[f][c]);
    ans[f][width] = '\0';
  }
  ans[height] = NULL;
  return ans;
}

char** join(char**a, char** b){
  size_t wA, wB, hA, hB;
  if(!dimension(&wA, &hA, a))
    return NULL; 
  
  if(!dimension(&wB, &hB, b))
    return NULL;

  if(hA != hB) return NULL;

  char** ans = allocFig(wA + wB, hA);
  if(!ans) return NULL;
  
  for(size_t f = 0; f < hA; ++f){
    for(size_t c = 0; c < wA; ++c)
      ans[f][c] = a[f][c];
    for(size_t c = 0; c < wB; ++c)
      ans[f][c + wA] = b[f][c];
    ans[f][wA + wB] = '\0';
  }
  ans[hA] = NULL;
  return ans;
}

char** up(char** a, char** b){
  size_t wA, wB, hA, hB;
  if(!dimension(&wA, &hA, a))
    return NULL; 
  
  if(!dimension(&wB, &hB, b))
    return NULL;

  if(wA != wB) return NULL;

  char** ans = allocFig(wA, hA + hB);
  if(!ans) return NULL;
  
  for(size_t f = 0; f < hA; ++f){
    for(size_t c = 0; c < wA; ++c)
      ans[f][c] = a[f][c];
    ans[f][wA] = 0;
  }

  for(size_t f = 0; f < hB; ++f){
    for(size_t c = 0; c < wB; ++c)
      ans[f + hA][c] = b[f][c];
    ans[f + hA][wB] = '\0';
  }
  ans[hA + hB] = NULL;
  return ans;
}
