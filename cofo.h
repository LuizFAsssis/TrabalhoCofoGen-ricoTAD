#ifdef _GCOFO_H_
#define _GCOFO_H_

#ifdef _GCOFO_C_
typedef struct _gcofo_ {
    int numItens;
    int maxItens;
    int cur;
    void **item;
} gCofo;

gCofo *gcofCreate(int max_itens);
int gcofInsert(gCofo *c, void *item);
void *gcofRemove(gCofo *c, void *key, int (*cmp)(void *, void *));
void *gcofQuery(gCofo *c, void *key, int (*cmp)(void *, void *));
void *gcofGetFirst(gCofo *c);
void *gcofGetNext(gCofo *c);
int gcofDestroy(gCofo *c);

#else
typedef struct _gcofo_ gCofo;

extern gCofo *gcofCreate(int max_itens);
extern int gcofInsert(gCofo *c, void *item);
extern void *gcofRemove(gCofo *c, void *key, int (*cmp)(void *, void *));
extern void *gcofQuery(gCofo *c, void *key, int (*cmp)(void *, void *));
extern void *gcofGetFirst(gCofo *c);
extern void *gcofGetNext(gCofo *c);
extern int gcofDestroy(gCofo *c);

#endif

#endif // _GCOFO_H_