//// Buruiana Andrei and David Andrei

#ifndef FILE_H
#define FILE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VEHICLES 10
#define MAX_NAME_LENGTH 32
#define MAX_TYPE_LENGTH 16
#define MAX_BRAND_LENGTH 16
#define MAX_PLATE_LENGTH 16
#define FILENAME "registry.dat"
#define INPUT_BUFFER_SIZE 32

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    char type[MAX_TYPE_LENGTH];
    char brand[MAX_BRAND_LENGTH];
    char licensePlate[MAX_PLATE_LENGTH];
    Person owner;
    int occupied;
} Vehicle;

typedef struct {
    Vehicle vehicles[MAX_VEHICLES];
    int count;
} Registry;

int saveRegistry(const Registry* registry);
int loadRegistry(Registry* registry);

#endif