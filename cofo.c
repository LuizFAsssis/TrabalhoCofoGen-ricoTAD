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
  if(g != NULL){
    if(g->cur < g->numItens - 1){
      g->cur++;
      return  g->item[g->cur];
    }
  }
  return NULL;
}
void *gcofGetFirst(gCofo *g){
  if(g != NULL){
    if(g->numItens > 0){
      g->cur = 0;
      return g->item[g->cur];
    } 
  }
  return NULL;
}
int gcofDestroy(gCofo *g){
  if(g != NULL){
    if(g->numItens == 0){
      free(g->item);
      free(g);
      return true;
    }
  }
  return false;
}
void *gcofQuery(gCofo *g, void *key, int(*cmp)(void *, void *)){
  if(g != NULL && key != NULL && g->numItens > 0){
    int status;
    for(int i = 0; i < g->numItens; i++){
      status = cmp(key, g->item[i]);
      if(status == true){return g->item[i];}
    }
  }
  return NULL;
}

void *gcofRemove(gCofo *g, void *key, int(*cmp)(void *, void *)){
  if(g != NULL && key != NULL && g->numItens > 0){
    int status = false; int indice = 0;
    void * removed;
    for(int i = 0; i < g->numItens; i++){
      status = cmp(key, g->item[i]);
      if(status == true){removed = g->item[i] ;indice = i ;break;}
    }
    if(status == true){ 
      for(int i = indice; i < g->numItens - 1; i++){
        g->item[i] = g->item[i + 1];
      }
      g->numItens--;
      return removed;
    }
  }
  return NULL;
}

void gcofClear(gCofo *g, void (*free_func)(void *)){  
  if(g != NULL){
    if(free_func != NULL){
      for(int i = 0; i < g->numItens; i++){
        free_func(g->item[i]);
      }
    }
    g->numItens = 0;
    g->cur = -1;
  }
}