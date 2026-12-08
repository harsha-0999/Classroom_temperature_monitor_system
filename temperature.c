 #include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_READINGS 100
#define MIN_TEMP 20.0
#define MAX_TEMP 30.0

struct Temperature {
    float value;
    char status[20];
};

void temperatureInput(struct Temperature readings[], int *count);
void rangeChecker(struct Temperature readings[], int count);
void alertGenerator(struct Temperature readings[], int count);
void reportViewer(struct Temperature readings[], int count);
void dataFileLogger(struct Temperature readings[], int count);

int main() {
    struct Temperature readings[MAX_READINGS];
    int count = 0;
    int choice;

    printf("===============================================\n");
    printf(" SIMPLE CLASSROOM TEMPERATURE MONITORING SYSTEM\n");
    printf("===============================================\n");

    do {
        printf("\n--------------- MAIN MENU ----------------\n");
        printf("1. Enter Temperature Reading\n");
        printf("2. Check Temperature Range\n");
        printf("3. Generate Alert\n");
        printf("4. View Temperature Report\n");
        printf("5. Save Data to File\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                temperatureInput(readings, &count);
                break;

            case 2:
                rangeChecker(readings, count);
                break;

            case 3:
                alertGenerator(readings, count);
                break;

            case 4:
                reportViewer(readings, count);
                break;

            case 5:
                dataFileLogger(readings, count);
                break;

            case 6:
                printf("\nExiting the system...\n");
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}

// MODULE 1: TEMPERATURE INPUT

void temperatureInput(struct Temperature readings[], int *count) {

    if (*count >= MAX_READINGS) {
        printf("Maximum readings reached!\n");
        return;
    }

    printf("Enter classroom temperature in Celsius: ");

    if (scanf("%f", &readings[*count].value) != 1) {
        printf("Invalid temperature input!\n");
        while (getchar() != '\n');
        return;
    }

    if (readings[*count].value < -273.15) {
        printf("Invalid temperature! Below absolute zero.\n");
        return;
    }

    strcpy(readings[*count].status, "Not Checked");

    (*count)++;

    printf("Temperature added successfully!\n");
}

// MODULE 2: RANGE CHECKER

void rangeChecker(struct Temperature readings[], int count) {

    int i;

    if (count == 0) {
        printf("No readings available.\n");
        return;
    }

    printf("\nTEMPERATURE RANGE CHECK\n");

    for (i = 0; i < count; i++) {

        if (readings[i].value >= MIN_TEMP &&
            readings[i].value <= MAX_TEMP) {

            strcpy(readings[i].status, "NORMAL");

        } else {
            strcpy(readings[i].status, "EXCESSIVE");
        }

        printf("Reading %d: %.2f C -> %s\n",
               i + 1,
               readings[i].value,
               readings[i].status);
    }
}

// MODULE 3: ALERT GENERATOR

void alertGenerator(struct Temperature readings[], int count) {

    int i, alertFound = 0;

    if (count == 0) {
        printf("No readings available.\n");
        return;
    }

    printf("\nALERT MESSAGES\n");

    for (i = 0; i < count; i++) {

        if (readings[i].value > MAX_TEMP) {
            printf("ALERT: Temperature %.2f C is too high!\n",
                   readings[i].value);
            alertFound = 1;
        }
        else if (readings[i].value < MIN_TEMP) {
            printf("ALERT: Temperature %.2f C is too low!\n",
                   readings[i].value);
            alertFound = 1;
        }
    }

    if (!alertFound) {
        printf("No alerts. Temperature is within safe range.\n");
    }
}

// MODULE 4: REPORT VIEWER

void reportViewer(struct Temperature readings[], int count) {

    int i;

    if (count == 0) {
        printf("No readings available.\n");
        return;
    }

    printf("\nTEMPERATURE REPORT\n");
    printf("%-10s %-20s %-15s\n",
           "Reading", "Temperature(C)", "Status");

    for (i = 0; i < count; i++) {

        printf("%-10d %-20.2f %-15s\n",
               i + 1,
               readings[i].value,
               readings[i].status);
    }

    printf("\nSafe Range: %.2f C - %.2f C\n",
           MIN_TEMP, MAX_TEMP);
}

// MODULE 5: DATA FILE LOGGER

void dataFileLogger(struct Temperature readings[], int count) {

    FILE *file;
    int i;

    if (count == 0) {
        printf("No data to save.\n");
        return;
    }

    file = fopen("temperature_log.txt", "w");

    if (file == NULL) {
        printf("Unable to create file.\n");
        return;
    }

    fprintf(file, "CLASSROOM TEMPERATURE REPORT\n");
    fprintf(file, "Reading\tTemperature(C)\tStatus\n");

    for (i = 0; i < count; i++) {

        fprintf(file, "%d\t%.2f\t\t%s\n",
                i + 1,
                readings[i].value,
                readings[i].status);
    }

    fprintf(file, "\nSafe Range: %.2f C - %.2f C\n",
            MIN_TEMP, MAX_TEMP);

    fclose(file);

    printf("Data saved successfully!\n");
    printf("File: temperature_log.txt\n");
}