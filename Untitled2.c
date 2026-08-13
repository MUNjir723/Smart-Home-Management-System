#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DEVICES 100
#define NAME_SIZE 50
#define TYPE_SIZE 30
#define FILE_NAME "smart_home.dat"

/* =========================
   DEVICE STRUCTURE
   ========================= */

typedef struct {
    int id;
    char name[NAME_SIZE];
    char type[TYPE_SIZE];
    int status;              // 1 = ON, 0 = OFF
    float energy;            // Energy consumption in Watts
    int priority;            // 1 = Critical, 2 = Important,
                             // 3 = Normal, 4 = Low
} Device;


/* =========================
   GLOBAL VARIABLES
   ========================= */

Device devices[MAX_DEVICES];
int deviceCount = 0;
float energyLimit = 1000.0;


/* =========================
   FUNCTION PROTOTYPES
   ========================= */

void clearInputBuffer();
void pauseScreen();

void addDevice();
void removeDevice();
void turnDeviceOnOff();
void displayDevices();
void searchDevice();
void sortDevices();
void calculateEnergy();
void optimizeEnergy();
void displaySmartHomeStatus();

void saveDevices();
void loadDevices();

int findDeviceByID(int id);
int findDeviceByName(char name[]);

void printPriority(int priority);
void printStatus(int status);

void sortByEnergy();
void sortByPriority();
void sortByName();

void setEnergyLimit();
void exitConfirmation();


/* =========================
   MAIN FUNCTION
   ========================= */

int main() {
    char userName[NAME_SIZE];
    int choice;

    printf("========================================================\n");
    printf("        SMART HOME MANAGEMENT SYSTEM\n");
    printf("========================================================\n");

    printf("\nEnter your name: ");
    fgets(userName, NAME_SIZE, stdin);

    userName[strcspn(userName, "\n")] = '\0';

    printf("\nWelcome to Smart Home Management System, %s!\n",
           userName);

    /* Load previously saved devices */
    loadDevices();

    printf("\nCurrent Maximum Energy Limit: %.2f W\n",
           energyLimit);

    do {
        printf("\n\n========================================================\n");
        printf("                    MAIN MENU\n");
        printf("========================================================\n");

        printf("1. Add Device\n");
        printf("2. Remove Device\n");
        printf("3. Turn Device ON/OFF\n");
        printf("4. View All Devices\n");
        printf("5. Search for a Device\n");
        printf("6. Sort Devices\n");
        printf("7. Calculate Energy Consumption\n");
        printf("8. Optimize Energy Usage\n");
        printf("9. Display Smart Home Status\n");
        printf("10. Set Energy Limit\n");
        printf("11. Exit\n");

        printf("--------------------------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        switch (choice) {

            case 1:
                addDevice();
                break;

            case 2:
                removeDevice();
                break;

            case 3:
                turnDeviceOnOff();
                break;

            case 4:
                displayDevices();
                break;

            case 5:
                searchDevice();
                break;

            case 6:
                sortDevices();
                break;

            case 7:
                calculateEnergy();
                break;

            case 8:
                optimizeEnergy();
                break;

            case 9:
                displaySmartHomeStatus();
                break;

            case 10:
                setEnergyLimit();
                break;

            case 11:
                exitConfirmation();
                break;

            default:
                printf("\nInvalid choice! Please select 1-11.\n");
        }

    } while (choice != 11);

    return 0;
}


/* =========================
   CLEAR INPUT BUFFER
   ========================= */

void clearInputBuffer() {
    int c;

    while ((c = getchar()) != '\n' && c != EOF);
}


/* =========================
   PAUSE SCREEN
   ========================= */

void pauseScreen() {
    printf("\nPress Enter to continue...");
    getchar();
}


/* =========================
   ADD DEVICE
   ========================= */

void addDevice() {

    if (deviceCount >= MAX_DEVICES) {
        printf("\nDevice storage is full!\n");
        return;
    }

    Device newDevice;

    printf("\n========================================================\n");
    printf("                    ADD DEVICE\n");
    printf("========================================================\n");

    /* Device ID */
    printf("Enter Device ID: ");

    if (scanf("%d", &newDevice.id) != 1) {
        printf("Invalid Device ID!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    /* Check duplicate ID */
    if (findDeviceByID(newDevice.id) != -1) {
        printf("Device ID already exists!\n");
        return;
    }

    /* Device Name */
    printf("Enter Device Name: ");
    fgets(newDevice.name, NAME_SIZE, stdin);
    newDevice.name[strcspn(newDevice.name, "\n")] = '\0';

    /* Device Type */
    printf("Enter Device Type: ");
    fgets(newDevice.type, TYPE_SIZE, stdin);
    newDevice.type[strcspn(newDevice.type, "\n")] = '\0';

    /* Status */
    printf("Enter Status (1 = ON, 0 = OFF): ");

    if (scanf("%d", &newDevice.status) != 1 ||
        (newDevice.status != 0 && newDevice.status != 1)) {

        printf("Invalid status!\n");
        clearInputBuffer();
        return;
    }

    /* Energy */
    printf("Enter Energy Consumption (W): ");

    if (scanf("%f", &newDevice.energy) != 1 ||
        newDevice.energy < 0) {

        printf("Invalid energy value!\n");
        clearInputBuffer();
        return;
    }

    /* Priority */
    printf("\nPriority Levels:\n");
    printf("1 - Critical\n");
    printf("2 - Important\n");
    printf("3 - Normal\n");
    printf("4 - Low\n");

    printf("Enter Priority: ");

    if (scanf("%d", &newDevice.priority) != 1 ||
        newDevice.priority < 1 ||
        newDevice.priority > 4) {

        printf("Invalid priority!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    devices[deviceCount] = newDevice;
    deviceCount++;

    saveDevices();

    printf("\nDevice added successfully!\n");
}


/* =========================
   REMOVE DEVICE
   ========================= */

void removeDevice() {

    int id;
    int index;

    printf("\nEnter Device ID to remove: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    index = findDeviceByID(id);

    if (index == -1) {
        printf("\nDevice not found!\n");
        return;
    }

    printf("\nDevice Found: %s\n", devices[index].name);

    for (int i = index; i < deviceCount - 1; i++) {
        devices[i] = devices[i + 1];
    }

    deviceCount--;

    saveDevices();

    printf("Device removed successfully!\n");
}


/* =========================
   FIND DEVICE BY ID
   LINEAR SEARCH
   ========================= */

int findDeviceByID(int id) {

    for (int i = 0; i < deviceCount; i++) {

        if (devices[i].id == id) {
            return i;
        }
    }

    return -1;
}


/* =========================
   FIND DEVICE BY NAME
   LINEAR SEARCH
   ========================= */

int findDeviceByName(char name[]) {

    for (int i = 0; i < deviceCount; i++) {

        if (strcasecmp(devices[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}


/* =========================
   TURN DEVICE ON/OFF
   ========================= */

void turnDeviceOnOff() {

    int id;
    int index;
    int status;

    printf("\nEnter Device ID: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    index = findDeviceByID(id);

    if (index == -1) {
        printf("\nDevice not found!\n");
        return;
    }

    printf("\nDevice: %s\n", devices[index].name);

    printStatus(devices[index].status);

    printf("\nEnter new status (1 = ON, 0 = OFF): ");

    if (scanf("%d", &status) != 1 ||
        (status != 0 && status != 1)) {

        printf("Invalid status!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    devices[index].status = status;

    saveDevices();

    printf("\nDevice status updated successfully!\n");
}


/* =========================
   DISPLAY ALL DEVICES
   ========================= */

void displayDevices() {

    if (deviceCount == 0) {
        printf("\nNo devices available.\n");
        return;
    }

    printf("\n");
    printf("================================================================================\n");
    printf("                         SMART HOME DEVICES\n");
    printf("================================================================================\n");

    printf("%-8s %-20s %-18s %-8s %-12s %-10s\n",
           "ID",
           "Device Name",
           "Type",
           "Status",
           "Energy(W)",
           "Priority");

    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < deviceCount; i++) {

        printf("%-8d %-20s %-18s %-8s %-12.2f %-10d\n",
               devices[i].id,
               devices[i].name,
               devices[i].type,
               devices[i].status ? "ON" : "OFF",
               devices[i].energy,
               devices[i].priority);
    }

    printf("================================================================================\n");
}


/* =========================
   SEARCH DEVICE
   ========================= */

void searchDevice() {

    int choice;
    int id;
    char name[NAME_SIZE];
    int index;

    printf("\n========================================================\n");
    printf("                    SEARCH DEVICE\n");
    printf("========================================================\n");

    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    if (choice == 1) {

        printf("Enter Device ID: ");
        scanf("%d", &id);
        clearInputBuffer();

        index = findDeviceByID(id);

    } else if (choice == 2) {

        printf("Enter Device Name: ");
        fgets(name, NAME_SIZE, stdin);

        name[strcspn(name, "\n")] = '\0';

        index = findDeviceByName(name);

    } else {

        printf("Invalid choice!\n");
        return;
    }

    if (index == -1) {
        printf("\nDevice not found!\n");
        return;
    }

    printf("\nDevice Found!\n");

    printf("---------------------------------------------\n");
    printf("Device ID       : %d\n", devices[index].id);
    printf("Device Name     : %s\n", devices[index].name);
    printf("Device Type     : %s\n", devices[index].type);
    printf("Status          : %s\n",
           devices[index].status ? "ON" : "OFF");
    printf("Energy          : %.2f W\n",
           devices[index].energy);

    printf("Priority        : ");
    printPriority(devices[index].priority);

    printf("---------------------------------------------\n");
}


/* =========================
   SORT DEVICES
   BUBBLE SORT
   ========================= */

void sortDevices() {

    int choice;

    if (deviceCount < 2) {
        printf("\nNot enough devices to sort.\n");
        return;
    }

    printf("\n========================================================\n");
    printf("                    SORT DEVICES\n");
    printf("========================================================\n");

    printf("1. Sort by Energy Consumption\n");
    printf("2. Sort by Priority\n");
    printf("3. Sort by Device Name\n");

    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    switch (choice) {

        case 1:
            sortByEnergy();
            printf("\nDevices sorted by energy consumption.\n");
            break;

        case 2:
            sortByPriority();
            printf("\nDevices sorted by priority.\n");
            break;

        case 3:
            sortByName();
            printf("\nDevices sorted by name.\n");
            break;

        default:
            printf("\nInvalid choice!\n");
            return;
    }

    displayDevices();
    saveDevices();
}


/* =========================
   SORT BY ENERGY
   BUBBLE SORT
   ========================= */

void sortByEnergy() {

    Device temp;

    for (int i = 0; i < deviceCount - 1; i++) {

        for (int j = 0; j < deviceCount - i - 1; j++) {

            if (devices[j].energy > devices[j + 1].energy) {

                temp = devices[j];
                devices[j] = devices[j + 1];
                devices[j + 1] = temp;
            }
        }
    }
}


/* =========================
   SORT BY PRIORITY
   ========================= */

void sortByPriority() {

    Device temp;

    for (int i = 0; i < deviceCount - 1; i++) {

        for (int j = 0; j < deviceCount - i - 1; j++) {

            if (devices[j].priority >
                devices[j + 1].priority) {

                temp = devices[j];
                devices[j] = devices[j + 1];
                devices[j + 1] = temp;
            }
        }
    }
}


/* =========================
   SORT BY NAME
   ========================= */

void sortByName() {

    Device temp;

    for (int i = 0; i < deviceCount - 1; i++) {

        for (int j = 0; j < deviceCount - i - 1; j++) {

            if (strcasecmp(devices[j].name,
                           devices[j + 1].name) > 0) {

                temp = devices[j];
                devices[j] = devices[j + 1];
                devices[j + 1] = temp;
            }
        }
    }
}


/* =========================
   CALCULATE ENERGY
   ========================= */

void calculateEnergy() {

    float totalEnergy = 0;

    for (int i = 0; i < deviceCount; i++) {

        if (devices[i].status == 1) {
            totalEnergy += devices[i].energy;
        }
    }

    printf("\n========================================================\n");
    printf("                 ENERGY CONSUMPTION\n");
    printf("========================================================\n");

    printf("Total Energy Consumption : %.2f W\n",
           totalEnergy);

    printf("Maximum Energy Limit    : %.2f W\n",
           energyLimit);

    if (totalEnergy > energyLimit) {

        printf("\nWARNING: Energy limit exceeded!\n");

        printf("Excess Energy           : %.2f W\n",
               totalEnergy - energyLimit);

    } else {

        printf("\nEnergy usage is within the allowed limit.\n");

        printf("Remaining Capacity      : %.2f W\n",
               energyLimit - totalEnergy);
    }
}


/* =========================
   ENERGY OPTIMIZATION
   GREEDY ALGORITHM
   ========================= */

void optimizeEnergy() {

    float totalEnergy = 0;
    float requiredReduction;

    int selected[MAX_DEVICES] = {0};

    /* Calculate current energy */
    for (int i = 0; i < deviceCount; i++) {

        if (devices[i].status == 1) {
            totalEnergy += devices[i].energy;
        }
    }

    printf("\n========================================================\n");
    printf("                ENERGY OPTIMIZATION\n");
    printf("========================================================\n");

    printf("Current Energy : %.2f W\n", totalEnergy);
    printf("Energy Limit   : %.2f W\n", energyLimit);

    if (totalEnergy <= energyLimit) {

        printf("\nEnergy usage is already within the limit.\n");
        return;
    }

    requiredReduction = totalEnergy - energyLimit;

    printf("\nEnergy limit exceeded by %.2f W\n",
           requiredReduction);

    printf("\nOptimization Recommendations:\n");

    /*
       Greedy Strategy:

       1. Find the lowest-priority ON device.
       2. Recommend turning it OFF.
       3. Repeat until the energy requirement is satisfied.

       Priority 4 is removed first,
       followed by priority 3,
       then priority 2.

       Priority 1 devices are preserved whenever possible.
    */

    while (requiredReduction > 0) {

        int selectedIndex = -1;

        /*
           Find the lowest-priority device.

           Among devices having the same priority,
           choose the device with the highest
           energy consumption.
        */

        for (int i = 0; i < deviceCount; i++) {

            if (devices[i].status == 1 &&
                selected[i] == 0 &&
                devices[i].priority != 1) {

                if (selectedIndex == -1 ||
                    devices[i].priority >
                    devices[selectedIndex].priority ||

                    (devices[i].priority ==
                     devices[selectedIndex].priority &&
                     devices[i].energy >
                     devices[selectedIndex].energy)) {

                    selectedIndex = i;
                }
            }
        }

        /*
           If no lower-priority device remains,
           optimization cannot reduce more energy.
        */

        if (selectedIndex == -1) {

            printf("\nNo more lower-priority devices can be turned OFF.\n");

            printf("Critical devices are being protected.\n");

            break;
        }

        printf("\n-> Turn OFF: %-20s | "
               "Energy: %.2f W | Priority: %d\n",
               devices[selectedIndex].name,
               devices[selectedIndex].energy,
               devices[selectedIndex].priority);

        requiredReduction -= devices[selectedIndex].energy;

        selected[selectedIndex] = 1;
    }

    /*
       Ask user whether recommendations should
       actually be applied.
    */

    char choice;

    printf("\nApply these recommendations automatically? (Y/N): ");

    scanf(" %c", &choice);
    clearInputBuffer();

    if (toupper(choice) == 'Y') {

        for (int i = 0; i < deviceCount; i++) {

            if (selected[i] == 1) {
                devices[i].status = 0;
            }
        }

        saveDevices();

        printf("\nOptimization completed successfully!\n");

        calculateEnergy();

    } else {

        printf("\nRecommendations were not applied.\n");
    }
}


/* =========================
   SMART HOME STATUS
   ========================= */

void displaySmartHomeStatus() {

    int onCount = 0;
    int offCount = 0;

    float totalEnergy = 0;

    printf("\n");
    printf("========================================================\n");
    printf("             SMART HOME STATUS DASHBOARD\n");
    printf("========================================================\n");

    for (int i = 0; i < deviceCount; i++) {

        if (devices[i].status == 1) {

            onCount++;
            totalEnergy += devices[i].energy;

        } else {

            offCount++;
        }
    }

    printf("Total Devices       : %d\n", deviceCount);
    printf("Devices ON           : %d\n", onCount);
    printf("Devices OFF          : %d\n", offCount);

    printf("Current Energy       : %.2f W\n", totalEnergy);
    printf("Energy Limit         : %.2f W\n", energyLimit);

    printf("--------------------------------------------------------\n");

    if (totalEnergy > energyLimit) {

        printf("System Status        : WARNING!\n");
        printf("Energy Usage         : OVER LIMIT\n");

    } else {

        printf("System Status        : NORMAL\n");
        printf("Energy Usage         : WITHIN LIMIT\n");
    }

    printf("========================================================\n");

    displayDevices();
}


/* =========================
   SET ENERGY LIMIT
   ========================= */

void setEnergyLimit() {

    float limit;

    printf("\nEnter Maximum Energy Limit (W): ");

    if (scanf("%f", &limit) != 1 ||
        limit <= 0) {

        printf("Invalid energy limit!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    energyLimit = limit;

    saveDevices();

    printf("\nEnergy limit updated to %.2f W\n",
           energyLimit);
}


/* =========================
   SAVE DEVICES
   BINARY FILE HANDLING
   ========================= */

void saveDevices() {

    FILE *file;

    file = fopen(FILE_NAME, "wb");

    if (file == NULL) {
        printf("\nError: Unable to save device data.\n");
        return;
    }

    fwrite(&deviceCount,
           sizeof(int),
           1,
           file);

    fwrite(&energyLimit,
           sizeof(float),
           1,
           file);

    fwrite(devices,
           sizeof(Device),
           deviceCount,
           file);

    fclose(file);
}


/* =========================
   LOAD DEVICES
   ========================= */

void loadDevices() {

    FILE *file;

    file = fopen(FILE_NAME, "rb");

    if (file == NULL) {

        /*
           File does not exist yet.
           Start with empty system.
        */

        deviceCount = 0;
        energyLimit = 1000.0;

        return;
    }

    fread(&deviceCount,
          sizeof(int),
          1,
          file);

    fread(&energyLimit,
          sizeof(float),
          1,
          file);

    if (deviceCount > MAX_DEVICES ||
        deviceCount < 0) {

        deviceCount = 0;
    }

    fread(devices,
          sizeof(Device),
          deviceCount,
          file);

    fclose(file);
}


/* =========================
   PRIORITY DISPLAY
   ========================= */

void printPriority(int priority) {

    switch (priority) {

        case 1:
            printf("1 - Critical\n");
            break;

        case 2:
            printf("2 - Important\n");
            break;

        case 3:
            printf("3 - Normal\n");
            break;

        case 4:
            printf("4 - Low\n");
            break;

        default:
            printf("Unknown\n");
    }
}


/* =========================
   STATUS DISPLAY
   ========================= */

void printStatus(int status) {

    if (status == 1) {
        printf("Current Status: ON\n");
    } else {
        printf("Current Status: OFF\n");
    }
}


/* =========================
   EXIT CONFIRMATION
   ========================= */

void exitConfirmation() {

    char choice;

    printf("\nAre you sure you want to exit? (Y/N): ");

    scanf(" %c", &choice);
    clearInputBuffer();

    if (toupper(choice) == 'Y') {

        saveDevices();

        printf("\n========================================================\n");
        printf("Thank you for using Smart Home Management System!\n");
        printf("All device information has been saved.\n");
        printf("========================================================\n");

        exit(0);

    } else {

        printf("\nReturning to main menu...\n");
    }
}
