//// Buruiana Andrei and David Andrei

#include "file.h"
#include <time.h>

void displayMenu(void);
void safeInputString(char* buffer, int size);
int safeInputInt(void);
void addVehicle(Registry* registry);
void removeVehicle(Registry* registry);
void sortRegistry(Registry* registry);
void showVehicleInfo(const Registry* registry);
void showAllVehicles(const Registry* registry);
void addRandomVehicle(Registry* registry);
void searchOwner(Registry* registry);
int findEmptySlot(const Registry* registry);
int isValidPosition(const Registry* registry, int position);
void generateRandomVehicle(Vehicle* vehicle);
void generateRandomPerson(Person* person);
int binarySearchOwner(const Registry* registry, const char* searchName);
int compareOwnerNames(const void* a, const void* b);
void showAvailableTypes(void);
void showAvailableBrands(void);
int validateVehicleType(const char* type);
int validateVehicleBrand(const char* brand);
void getValidVehicleType(char* type, int maxLength);
void getValidVehicleBrand(char* brand, int maxLength);
int validateAge(int age);
int getValidAge(void);

int main(void) {
    Registry registry;
    int choice;
    
    srand((unsigned int)time(NULL));
    
    loadRegistry(&registry);
    
    printf("Welcome to Vehicle Registry System!\n\n");
    
    do {
        displayMenu();
        choice = safeInputInt();
        
        switch (choice) {
            case 1:
                addVehicle(&registry);
                break;
            case 2:
                removeVehicle(&registry);
                break;
            case 3:
                sortRegistry(&registry);
                break;
            case 4:
                showVehicleInfo(&registry);
                break;
            case 5:
                showAllVehicles(&registry);
                break;
            case 6:
                addRandomVehicle(&registry);
                break;
            case 7:
                searchOwner(&registry);
                break;
            case 0:
                printf("Saving registry and exiting...\n");
                saveRegistry(&registry);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        printf("\n");
    } while (choice != 0);
    
    return 0;
}

void displayMenu(void) {
    printf("1. Add vehicle\n");
    printf("2. Remove vehicle\n");
    printf("3. Sort\n");
    printf("4. Info\n");
    printf("5. Show all\n");
    printf("6. Add random\n");
    printf("7. Search\n");
    printf("0. Quit\n");
    printf("Choice: ");
}

void safeInputString(char* buffer, int size) {
    fgets(buffer, size, stdin);
    char* newline = strchr(buffer, '\n');
    if (newline) {
        *newline = '\0';
    }
}

int safeInputInt(void) {
    char buffer[INPUT_BUFFER_SIZE];
    fgets(buffer, INPUT_BUFFER_SIZE, stdin);
    return atoi(buffer);
}

void addVehicle(Registry* registry) {
    if (registry->count >= MAX_VEHICLES) {
        printf("Error: Registry is full. Cannot add more vehicles.\n");
        return;
    }
    
    int slot = findEmptySlot(registry);
    if (slot == -1) {
        printf("Error: No available slots in registry.\n");
        return;
    }
    
    Vehicle* vehicle = &registry->vehicles[slot];
    
    getValidVehicleType(vehicle->type, MAX_TYPE_LENGTH);
    
    getValidVehicleBrand(vehicle->brand, MAX_BRAND_LENGTH);
    
    printf("Enter license plate (format: ABC123): ");
    safeInputString(vehicle->licensePlate, MAX_PLATE_LENGTH);
    
    printf("Enter owner name: ");
    safeInputString(vehicle->owner.name, MAX_NAME_LENGTH);
    
    vehicle->owner.age = getValidAge();
    
    vehicle->occupied = 1;
    registry->count++;
    
    printf("Vehicle added successfully!\n");
}

void removeVehicle(Registry* registry) {
    if (registry->count == 0) {
        printf("Error: Registry is empty. No vehicles to remove.\n");
        return;
    }
    
    printf("Enter position to remove (1-%d): ", MAX_VEHICLES);
    int userPosition = safeInputInt();
    int position = userPosition - 1;
    
    if (userPosition < 1 || userPosition > MAX_VEHICLES) {
        printf("Error: Invalid position. Position must be between 1 and %d.\n", MAX_VEHICLES);
        return;
    }
    
    if (!registry->vehicles[position].occupied) {
        printf("Error: No vehicle at position %d.\n", userPosition);
        return;
    }
    
    registry->vehicles[position].occupied = 0;
    registry->count--;
    
    printf("Vehicle at position %d removed successfully!\n", userPosition);
}

void sortRegistry(Registry* registry) {
    if (registry->count == 0) {
        printf("Registry is empty. Nothing to sort.\n");
        return;
    }
    
    Vehicle tempVehicles[MAX_VEHICLES];
    int occupiedCount = 0;
    
    for (int i = 0; i < MAX_VEHICLES; i++) {
        if (registry->vehicles[i].occupied) {
            tempVehicles[occupiedCount++] = registry->vehicles[i];
        }
    }
    
    qsort(tempVehicles, occupiedCount, sizeof(Vehicle), compareOwnerNames);
    
    for (int i = 0; i < MAX_VEHICLES; i++) {
        registry->vehicles[i].occupied = 0;
    }
    
    for (int i = 0; i < occupiedCount; i++) {
        registry->vehicles[i] = tempVehicles[i];
        registry->vehicles[i].occupied = 1;
    }
    
    registry->count = occupiedCount;
    printf("Registry sorted by owner name.\n");
}

int compareOwnerNames(const void* a, const void* b) {
    const Vehicle* vehicleA = (const Vehicle*)a;
    const Vehicle* vehicleB = (const Vehicle*)b;
    return strcmp(vehicleA->owner.name, vehicleB->owner.name);
}

void showVehicleInfo(const Registry* registry) {
    if (registry->count == 0) {
        printf("Registry is empty.\n");
        return;
    }
    
    printf("Enter position to show (1-%d): ", MAX_VEHICLES);
    int userPosition = safeInputInt();
    int position = userPosition - 1;
    
    if (userPosition < 1 || userPosition > MAX_VEHICLES) {
        printf("Error: Invalid position. Position must be between 1 and %d.\n", MAX_VEHICLES);
        return;
    }
    
    if (!registry->vehicles[position].occupied) {
        printf("Error: No vehicle at position %d.\n", userPosition);
        return;
    }
    
    const Vehicle* vehicle = &registry->vehicles[position];
    printf("Vehicle at position %d:\n", userPosition);
    printf("  Type: %s\n", vehicle->type);
    printf("  Brand: %s\n", vehicle->brand);
    printf("  License Plate: %s\n", vehicle->licensePlate);
    printf("  Owner: %s (age %d)\n", vehicle->owner.name, vehicle->owner.age);
}

void showAllVehicles(const Registry* registry) {
    if (registry->count == 0) {
        printf("Registry is empty.\n");
        return;
    }
    
    printf("Vehicle Registry (%d/%d vehicles):\n", registry->count, MAX_VEHICLES);
    printf("%-3s %-12s %-12s %-12s %-15s %-3s\n", 
           "Pos", "Type", "Brand", "Plate", "Owner", "Age");
    printf("%-3s %-12s %-12s %-12s %-15s %-3s\n", 
           "---", "----", "-----", "-----", "-----", "---");
    
    for (int i = 0; i < MAX_VEHICLES; i++) {
        if (registry->vehicles[i].occupied) {
            const Vehicle* vehicle = &registry->vehicles[i];
            printf("%-3d %-12s %-12s %-12s %-15s %-3d\n",
                   i + 1,
                   vehicle->type,
                   vehicle->brand,
                   vehicle->licensePlate,
                   vehicle->owner.name,
                   vehicle->owner.age);
        }
    }
}

void addRandomVehicle(Registry* registry) {
    if (registry->count >= MAX_VEHICLES) {
        printf("Error: Registry is full. Cannot add more vehicles.\n");
        return;
    }
    
    int slot = findEmptySlot(registry);
    if (slot == -1) {
        printf("Error: No available slots in registry.\n");
        return;
    }
    
    Vehicle* vehicle = &registry->vehicles[slot];
    generateRandomVehicle(vehicle);
    vehicle->occupied = 1;
    registry->count++;
    
    printf("Random vehicle added successfully at position %d!\n", slot + 1);
    printf("  Type: %s\n", vehicle->type);
    printf("  Brand: %s\n", vehicle->brand);
    printf("  License Plate: %s\n", vehicle->licensePlate);
    printf("  Owner: %s (age %d)\n", vehicle->owner.name, vehicle->owner.age);
}

void generateRandomVehicle(Vehicle* vehicle) {
    const char* types[] = {"Car", "Truck", "Motorcycle", "Van", "SUV", "Bus", "Taxi", "Pickup", "Sedan", "Coupe"};
    const char* brands[] = {"Toyota", "Honda", "Ford", "BMW", "Mercedes", "Audi", "Volvo", "Nissan", "Mazda", "Subaru"};
    
    strcpy(vehicle->type, types[rand() % 10]);
    strcpy(vehicle->brand, brands[rand() % 10]);
    
    sprintf(vehicle->licensePlate, "%c%c%c%03d", 
            'A' + rand() % 26, 
            'A' + rand() % 26, 
            'A' + rand() % 26, 
            rand() % 1000);
    
    generateRandomPerson(&vehicle->owner);
}

void generateRandomPerson(Person* person) {
    const char* names[] = {"John", "Jane", "Mike", "Sarah", "David", "Emma", "Chris", "Anna", "Tom", "Lisa"};
    const char* surnames[] = {"Smith", "Johnson", "Brown", "Davis", "Miller", "Wilson", "Moore", "Taylor", "Anderson", "Jackson"};
    
    sprintf(person->name, "%s %s", 
            names[rand() % 10], 
            surnames[rand() % 10]);
    
    person->age = 18 + rand() % 82;  // Random age 18-99 (18 + 0-81)
}

void searchOwner(Registry* registry) {
    if (registry->count == 0) {
        printf("Registry is empty.\n");
        return;
    }
    
    sortRegistry(registry);
    
    char searchName[MAX_NAME_LENGTH];
    printf("Enter owner name to search for: ");
    safeInputString(searchName, MAX_NAME_LENGTH);
    
    int found = binarySearchOwner(registry, searchName);
    
    if (found != -1) {
        printf("Found vehicle:\n");
        const Vehicle* vehicle = &registry->vehicles[found];
        printf("  Position: %d\n", found + 1);
        printf("  Type: %s\n", vehicle->type);
        printf("  Brand: %s\n", vehicle->brand);
        printf("  License Plate: %s\n", vehicle->licensePlate);
        printf("  Owner: %s (age %d)\n", vehicle->owner.name, vehicle->owner.age);
    } else {
        printf("No vehicle found with owner name containing '%s'.\n", searchName);
    }
}

int binarySearchOwner(const Registry* registry, const char* searchName) {
    int indices[MAX_VEHICLES];
    int count = 0;
    
    for (int i = 0; i < MAX_VEHICLES; i++) {
        if (registry->vehicles[i].occupied) {
            indices[count++] = i;
        }
    }
    
    int left = 0;
    int right = count - 1;
    int found = -1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int vehicleIndex = indices[mid];
        const char* ownerName = registry->vehicles[vehicleIndex].owner.name;
        
        if (strstr(ownerName, searchName) != NULL) {
            found = vehicleIndex;
            right = mid - 1;
        } else if (strcmp(ownerName, searchName) < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    if (found == -1) {
        for (int i = 0; i < count; i++) {
            int vehicleIndex = indices[i];
            if (strstr(registry->vehicles[vehicleIndex].owner.name, searchName) != NULL) {
                return vehicleIndex;
            }
        }
    }
    
    return found;
}

int findEmptySlot(const Registry* registry) {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        if (!registry->vehicles[i].occupied) {
            return i;
        }
    }
    return -1;
}

int isValidPosition(const Registry* registry, int position) {
    return (position >= 0 && position < MAX_VEHICLES && registry->vehicles[position].occupied);
}

void showAvailableTypes(void) {
    printf("Available vehicle types:\n");
    printf("Car, Truck, Motorcycle, Van, SUV, Bus, Taxi, Pickup, Sedan, Coupe\n");
}

void showAvailableBrands(void) {
    printf("Available vehicle brands:\n");
    printf("Toyota, Honda, Ford, BMW, Mercedes, Audi, Volvo, Nissan, Mazda, Subaru\n");
}

int validateVehicleType(const char* type) {
    const char* validTypes[] = {"Car", "Truck", "Motorcycle", "Van", "SUV", "Bus", "Taxi", "Pickup", "Sedan", "Coupe"};
    int numTypes = 10;
    
    for (int i = 0; i < numTypes; i++) {
        if (strcmp(type, validTypes[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int validateVehicleBrand(const char* brand) {
    const char* validBrands[] = {"Toyota", "Honda", "Ford", "BMW", "Mercedes", "Audi", "Volvo", "Nissan", "Mazda", "Subaru"};
    int numBrands = 10;
    
    for (int i = 0; i < numBrands; i++) {
        if (strcmp(brand, validBrands[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void getValidVehicleType(char* type, int maxLength) {
    do {
        showAvailableTypes();
        printf("Enter vehicle type: ");
        safeInputString(type, maxLength);
        
        if (!validateVehicleType(type)) {
            printf("Error: Invalid vehicle type. Please choose from the available options.\n\n");
        }
    } while (!validateVehicleType(type));
}

void getValidVehicleBrand(char* brand, int maxLength) {
    do {
        showAvailableBrands();
        printf("Enter vehicle brand: ");
        safeInputString(brand, maxLength);
        
        if (!validateVehicleBrand(brand)) {
            printf("Error: Invalid vehicle brand. Please choose from the available options.\n\n");
        }
    } while (!validateVehicleBrand(brand));
}

int validateAge(int age) {
    return (age >= 18 && age <= 99);
}

int getValidAge(void) {
    int age;
    do {
        printf("Enter owner age (18-99): ");
        age = safeInputInt();
        
        if (!validateAge(age)) {
            printf("Error: Age must be between 18 and 99 years old.\n");
        }
    } while (!validateAge(age));
    
    return age;
}