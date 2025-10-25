#ifndef _VEHICLE_H_
#define _VEHICLE_H_

typedef struct {
    char modelo[30];
    int ano;
    float preco;
} Vehicle;

Vehicle *vehicleCreate(const char *modelo, int ano, float preco);
void freeVehicle(void *v);
void printVehicle(Vehicle *v);
int cmpModel(void *key, void *item);
int cmpYear(void* key, void* item);
int cmpPrice(void* key, void* item);

#endif

