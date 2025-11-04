//// Buruiana Andrei and David Andrei

#include "file.h"

int saveRegistry(const Registry* registry) {
    FILE* file = fopen(FILENAME, "wb");
    if (file == NULL) {
        printf("Error: Could not save registry to file.\n");
        return 0;
    }
    
    size_t written = fwrite(registry, sizeof(Registry), 1, file);
    fclose(file);
    
    if (written != 1) {
        printf("Error: Could not write registry data to file.\n");
        return 0;
    }
    
    return 1;
}

int loadRegistry(Registry* registry) {
    FILE* file = fopen(FILENAME, "rb");
    if (file == NULL) {
        registry->count = 0;
        for (int i = 0; i < MAX_VEHICLES; i++) {
            registry->vehicles[i].occupied = 0;
        }
        return 1;
    }
    
    size_t read = fread(registry, sizeof(Registry), 1, file);
    fclose(file);
    
    if (read != 1) {
        printf("Error: Could not read registry data from file.\n");
        registry->count = 0;
        for (int i = 0; i < MAX_VEHICLES; i++) {
            registry->vehicles[i].occupied = 0;
        }
        return 0;
    }
    
    return 1;
}