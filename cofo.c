#ifndef _GCOFO_C
#define _GCOFO_C
#define true 1
#define false 0

#include <stdio.h>
#include <stdlib.h>
#include "cofo.h"

gCofo *gcofCreate(int max_itens){
  gCofo *gc;
  if(max_itens <=  0){return NULL;}
  gc = (gCofo*) malloc(sizeof(gCofo));
  if(gc == NULL){ return NULL;}
  gc->item = (void **)malloc(sizeof(void *) * max_itens);
  if(!(gc->item)){
    free(gc);
    return NULL;
  }
  gc->numItens = 0;
  gc->maxItens = max_itens;
  gc->cur = -1;
  return gc;
}
int gcofInsert(gCofo *g, void *item){
  if(!g || !item || g->numItens >= g->maxItens ){ return false; }
  g->item[g->numItens] = item; 
  g->numItens++;
  return true;
}
void *gcofGetNext(gCofo *g){
  if(!g || g->cur >= g->numItens - 1){return NULL;}
  g->cur++;
  return  g->item[g->cur];
}