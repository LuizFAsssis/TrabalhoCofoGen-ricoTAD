#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vehicle.h"

#define true 1
#define false 0

Vehicle *vehicleCreate(const char* modelo, int ano, float preco){
    Vehicle *v = (Vehicle *)malloc(sizeof(Vehicle));
    if(v != NULL){
        strncpy(v->modelo, modelo, 29);
        v->modelo[29] = '\0';
        v->ano = ano;
        v->preco = preco;
    }
    return v;
}
void freeVehicle(void *item){
    if(item != NULL){
        Vehicle *v = (Vehicle*)item;
        free(v);
    }
}
void printVehicle(Vehicle* v) {
    if (v != NULL) {
        printf("Modelo: %-25s | Ano: %d | Preco: R$ %.2f\n", v->modelo, v->ano, v->preco);
    }
}
int cmpModel(void *key, void *item){
    char *modelo = (char *)key;
    Vehicle *v = (Vehicle *)item;
    if(strcmp(modelo,v->modelo) == 0){
        return true;
    }
    return false;
}
int cmpYear(void *key, void *item){
    int *ano = (int *)key;
    Vehicle *v = (Vehicle *)item;

    if(*ano == v->ano){
        return true;
    }
    return false;
}
int cmpPrice(void *key, void *item){
    float *preco = (float *)key;
    Vehicle *v = (Vehicle *)item;

    if((*preco - v->preco) < 0.01 && 
        (*preco - v->preco) > -0.01){
        return true;
    }
    return false;
}


