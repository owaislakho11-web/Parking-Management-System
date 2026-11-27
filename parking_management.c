/*
 * PARKING MANAGEMENT SYSTEM - Programming Fundamentals Final Project
 * Mohammed Owais Lakho  (26K-0838): menu, parking status, statistics, clear data
 * Muhammad Hussain Khan (26K-0827): add, search, exit, fee, files, history
 * Files: parking.txt (parked vehicles + totals), history.txt (bills of exited vehicles)
 */

#include <stdio.h>
#include <string.h>

#define MAX_SPOTS  20
#define CAR_RATE   50     // Rs per hour
#define BIKE_RATE  20     // Rs per hour

// one parking spot
struct Vehicle {
    char number[15];
    char owner[20];       // one word only, e.g. Ali
    char type;            // 'C' = Car, 'B' = Bike
    int  entryHour;
    int  entryMinute;
    int  occupied;        // 1 = taken, 0 = free
};

struct Vehicle parking[MAX_SPOTS];   // all spots start free (0)
int totalIncome = 0;
int totalExited = 0;

// function prototypes
void saveData();
void loadData();
void saveHistory(int spot, int exitHour, int exitMinute, int fee);
void showHistory();
void makeCapital(char text[]);
int  findVehicle(char number[]);
void printType(char type);
int  calculateFee(char type, int minutesParked);
void addVehicle();
void searchVehicle();
void exitVehicle();
void showStatus();
void showStatistics();
void clearAllData();


/* FILE HANDLING (Hussain) 
 * parking.txt : line 1 = totalIncome totalExited
 *               other lines = spot number type hour minute owner
 * history.txt : number type owner entryHour entryMinute exitHour exitMinute fee
 */

// saves totals and parked vehicles (called after every park/exit)
void saveData()
{
    int i;
    FILE *file = fopen("parking.txt", "w");    // "w" replaces old data

    if (file == NULL) {
        printf("Error: could not save the file!\n");
        return;
    }

    fprintf(file, "%d %d\n", totalIncome, totalExited);

    for (i = 0; i < MAX_SPOTS; i++) {
        if (parking[i].occupied == 1) {
            fprintf(file, "%d %s %c %d %d %s\n", i, parking[i].number, parking[i].type,
                    parking[i].entryHour, parking[i].entryMinute, parking[i].owner);
        }
    }

    fclose(file);
}

// reads saved data when the program starts
void loadData()
{
    int spot, hour, minute;
    char number[15], owner[20], type;
    FILE *file = fopen("parking.txt", "r");

    if (file == NULL) {          // file not created yet
        printf("No saved data. Starting with an empty parking.\n");
        return;
    }

    fscanf(file, "%d %d", &totalIncome, &totalExited);

    // each loop reads one full vehicle line (6 values)
    while (fscanf(file, "%d %s %c %d %d %s", &spot, number, &type, &hour, &minute, owner) == 6) {
        if (spot >= 0 && spot < MAX_SPOTS) {
            strcpy(parking[spot].number, number);
            strcpy(parking[spot].owner, owner);
            parking[spot].type        = type;
            parking[spot].entryHour   = hour;
            parking[spot].entryMinute = minute;
            parking[spot].occupied    = 1;
        }
    }

    fclose(file);
    printf("Saved data loaded successfully.\n");
}

// adds one bill to history.txt ("a" adds at the end, old bills stay)
void saveHistory(int spot, int exitHour, int exitMinute, int fee)
{
    FILE *file = fopen("history.txt", "a");

    if (file == NULL) {
        printf("Error: could not save history!\n");
        return;
    }

    fprintf(file, "%s %c %s %d %d %d %d %d\n", parking[spot].number, parking[spot].type,
            parking[spot].owner, parking[spot].entryHour, parking[spot].entryMinute,
            exitHour, exitMinute, fee);

    fclose(file);
}

// reads history.txt and prints every bill
void showHistory()
{
    char number[15], owner[20], type;
    int inHour, inMinute, outHour, outMinute, fee;
    int count = 0;
    FILE *file = fopen("history.txt", "r");

    printf("\n------ EXIT HISTORY ------\n");

    if (file == NULL) {
        printf("No history yet.\n");
        return;
    }

    // each loop reads one bill (8 values)
    while (fscanf(file, "%s %c %s %d %d %d %d %d", number, &type, owner,
                  &inHour, &inMinute, &outHour, &outMinute, &fee) == 8) {
        count++;
        printf("%d. %-10s ", count, number);
        printType(type);
        printf("  %-10s %02d:%02d - %02d:%02d  Rs %d\n", owner, inHour, inMinute, outHour, outMinute, fee);
    }

    fclose(file);

    if (count == 0) {
        printf("No history yet.\n");
    }
    else {
        printf("Total records: %d\n", count);
    }
}


/* HELPER FUNCTIONS (Hussain) */

// changes small letters to capital, so khi-123 and KHI-123 are the same
// in ASCII a small letter is 32 more than its capital ('a' = 97, 'A' = 65)
void makeCapital(char text[])
{
    int i;

    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = text[i] - 32;
        }
    }
}

// returns spot index of the vehicle, or -1 if not found
int findVehicle(char number[])
{
    int i;

    for (i = 0; i < MAX_SPOTS; i++) {
        if (parking[i].occupied == 1 && strcmp(parking[i].number, number) == 0) {
            return i;
        }
    }

    return -1;
}

// prints Car or Bike
void printType(char type)
{
    switch (type) {
        case 'C':
            printf("Car ");
            break;

        case 'B':
            printf("Bike");
            break;
    }
}

// fee = hours x rate (minimum 1 hour)
int calculateFee(char type, int minutesParked)
{
    int hoursParked = minutesParked / 60;     // extra minutes are not charged
    int rate = 0;

    if (hoursParked == 0) {
        hoursParked = 1;
    }

    switch (type) {
        case 'C':
            rate = CAR_RATE;
            break;

        case 'B':
            rate = BIKE_RATE;
            break;
    }

    return hoursParked * rate;
}


/* ADD VEHICLE (Hussain) */
void addVehicle()
{
    int i;
    int freeSpot = -1;
    char number[15];
    char type;
    int hour, minute;

    printf("\n------ PARK A VEHICLE ------\n");

    // find first free spot
    for (i = 0; i < MAX_SPOTS; i++) {
        if (parking[i].occupied == 0) {
            freeSpot = i;
            break;
        }
    }

    if (freeSpot == -1) {
        printf("Sorry, the parking is full!\n");
        return;
    }

    printf("Enter vehicle number (e.g. KHI-123): ");
    scanf("%s", number);
    makeCapital(number);

    if (findVehicle(number) != -1) {
        printf("This vehicle is already parked!\n");
        return;
    }

    printf("Enter vehicle type (C = Car, B = Bike): ");
    scanf(" %c", &type);

    // accept small and capital letters
    switch (type) {
        case 'C':
        case 'c':
            type = 'C';
            break;

        case 'B':
        case 'b':
            type = 'B';
            break;

        default:
            printf("Invalid type! Please enter C or B.\n");
            return;
    }

    printf("Enter owner name (one word): ");
    scanf("%s", parking[freeSpot].owner);

    printf("Enter entry time in 24-hour format (HH MM): ");
    scanf("%d %d", &hour, &minute);

    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        printf("Invalid time! Hour must be 0-23 and minute 0-59.\n");
        return;
    }

    // store the vehicle in the free spot
    strcpy(parking[freeSpot].number, number);
    parking[freeSpot].type        = type;
    parking[freeSpot].entryHour   = hour;
    parking[freeSpot].entryMinute = minute;
    parking[freeSpot].occupied    = 1;

    saveData();

    printf("Vehicle parked successfully at Spot %d.\n", freeSpot + 1);   // spots shown from 1
}


/* SEARCH VEHICLE (Hussain) */
void searchVehicle()
{
    char number[15];
    int spot;

    printf("\n------ SEARCH VEHICLE ------\n");
    printf("Enter vehicle number: ");
    scanf("%s", number);
    makeCapital(number);

    spot = findVehicle(number);

    if (spot == -1) {
        printf("Vehicle not found in the parking.\n");
        return;
    }

    printf("\nVehicle found!\n");
    printf("Vehicle number : %s\n", parking[spot].number);
    printf("Owner name     : %s\n", parking[spot].owner);
    printf("Vehicle type   : ");
    printType(parking[spot].type);
    printf("\n");
    printf("Spot number    : %d\n", spot + 1);
    printf("Entry time     : %02d:%02d\n", parking[spot].entryHour, parking[spot].entryMinute);
}


/* VEHICLE EXIT (Hussain)  */
void exitVehicle()
{
    char number[15];
    int spot;
    int exitHour, exitMinute;
    int entryInMinutes, exitInMinutes, minutesParked;
    int fee;

    printf("\n------ VEHICLE EXIT ------\n");

    printf("Enter vehicle number: ");
    scanf("%s", number);
    makeCapital(number);

    spot = findVehicle(number);

    if (spot == -1) {
        printf("Vehicle not found in the parking.\n");
        return;
    }

    printf("Enter exit time in 24-hour format (HH MM): ");
    scanf("%d %d", &exitHour, &exitMinute);

    // convert both times to minutes (10:15 = 615) and subtract
    entryInMinutes = parking[spot].entryHour * 60 + parking[spot].entryMinute;
    exitInMinutes  = exitHour * 60 + exitMinute;
    minutesParked  = exitInMinutes - entryInMinutes;

    if (minutesParked < 0) {
        printf("Exit time cannot be before entry time!\n");
        return;
    }

    fee = calculateFee(parking[spot].type, minutesParked);

    // bill
    printf("\n=========== PARKING BILL ===========\n");
    printf("Vehicle number : %s\n", parking[spot].number);
    printf("Owner name     : %s\n", parking[spot].owner);
    printf("Vehicle type   : ");
    printType(parking[spot].type);
    printf("\n");
    printf("Spot number    : %d\n", spot + 1);
    printf("Entry time     : %02d:%02d\n", parking[spot].entryHour, parking[spot].entryMinute);
    printf("Exit time      : %02d:%02d\n", exitHour, exitMinute);
    printf("Time parked    : %d hour(s) %d minute(s)\n", minutesParked / 60, minutesParked % 60);
    printf("------------------------------------\n");
    printf("TOTAL FEE      : Rs %d\n", fee);
    printf("====================================\n");

    saveHistory(spot, exitHour, exitMinute, fee);

    totalIncome = totalIncome + fee;
    totalExited = totalExited + 1;

    parking[spot].occupied = 0;      // free the spot
    saveData();

    printf("Spot %d is now free.\n", spot + 1);
}


/*  PARKING STATUS (Owais) */
void showStatus()
{
    int i;
    int takenSpots = 0;

    printf("\n------ PARKING STATUS ------\n");

    for (i = 0; i < MAX_SPOTS; i++) {
        if (parking[i].occupied == 1) {
            printf("Spot %d : %s (", i + 1, parking[i].number);
            printType(parking[i].type);
            printf(")\n");
            takenSpots++;
        }
        else {
            printf("Spot %d : FREE\n", i + 1);
        }
    }

    printf("----------------------------\n");
    printf("Taken spots : %d\n", takenSpots);
    printf("Free spots  : %d\n", MAX_SPOTS - takenSpots);
}


/*  STATISTICS (Owais)*/
void showStatistics()
{
    int i;
    int cars = 0;
    int bikes = 0;

    // count parked cars and bikes
    for (i = 0; i < MAX_SPOTS; i++) {
        if (parking[i].occupied == 1) {
            switch (parking[i].type) {
                case 'C':
                    cars++;
                    break;

                case 'B':
                    bikes++;
                    break;
            }
        }
    }

    printf("\n------ STATISTICS ------\n");
    printf("Cars parked now     : %d\n", cars);
    printf("Bikes parked now    : %d\n", bikes);
    printf("Free spots          : %d\n", MAX_SPOTS - cars - bikes);
    printf("Vehicles exited     : %d\n", totalExited);
    printf("Total income        : Rs %d\n", totalIncome);
}


/* CLEAR ALL DATA (Owais)  */
void clearAllData()
{
    int i;
    char confirm;
    FILE *file;

    printf("\nThis will delete ALL vehicles, totals and history.\n");
    printf("Are you sure? (Y/N): ");
    scanf(" %c", &confirm);

    if (confirm != 'Y' && confirm != 'y') {
        printf("Nothing was deleted.\n");
        return;
    }

    for (i = 0; i < MAX_SPOTS; i++) {
        parking[i].occupied = 0;
    }
    totalIncome = 0;
    totalExited = 0;

    saveData();                              // parking.txt becomes empty

    file = fopen("history.txt", "w");        // "w" empties the history file
    if (file != NULL) {
        fclose(file);
    }

    printf("All data cleared.\n");
}


/* MAIN (Owais) */
int main()
{
    char choice;     // char, so typing a letter does not break the menu

    loadData();

    do {
        printf("\n========= PARKING MANAGEMENT SYSTEM =========\n");
        printf("1. Park a Vehicle\n");
        printf("2. Search a Vehicle\n");
        printf("3. Vehicle Exit (Bill)\n");
        printf("4. Parking Status\n");
        printf("5. Statistics\n");
        printf("6. Exit History\n");
        printf("7. Clear All Data\n");
        printf("0. Exit Program\n");
        printf("Enter your choice: ");
        scanf(" %c", &choice);       // space skips the leftover Enter key

        switch (choice) {
            case '1':
                addVehicle();
                break;

            case '2':
                searchVehicle();
                break;

            case '3':
                exitVehicle();
                break;

            case '4':
                showStatus();
                break;

            case '5':
                showStatistics();
                break;

            case '6':
                showHistory();
                break;

            case '7':
                clearAllData();
                break;

            case '0':
                printf("Thank you! Goodbye.\n");
                break;

            default:
                printf("Invalid choice! Please enter a number from 0 to 7.\n");
        }

    } while (choice != '0');

    return 0;
}
