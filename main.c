#include <stdio.h>
#include <stdlib.h>

#define MAX 20
#define SLABS 6

struct Appliance {
    char name[30];
    float watts;
    float hours;          // daily use
    float peakHours;      // hours (out of daily use) used in peak time
    float standbyWatts;   // power drawn while the appliance is off
};

struct Appliance list[MAX];
int count = 0;               // appliance counter global variable
float budget = 300;          // monthly budget in kWh

// Tariff slabs (non-editable - based on gov data I collected)
float limits[SLABS] = {75, 200, 300, 400, 600, 1000000};
float rates[SLABS]  = {5.26, 7.20, 7.59, 8.02, 12.67, 14.61};

// Extra charge per kWh used in peak hours (assumed value)
float peakExtraRate = 2.0;

// ---------- input helpers ----------
// Throws away everything left in the input line
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Keeps asking until the user types a number between min and max
float readFloat(char message[], float min, float max) {
    float value;

    while (1) {
        printf("%s", message);
        int result = scanf("%f", &value);

        if (result == EOF) {
            exit(0);
        }
        clearBuffer();

        if (result == 1 && value >= min && value <= max) {
            return value;
        }
        printf("Invalid! Enter a number from %.1f to %.1f.\n", min, max);
    }
}

int readInt(char message[], int min, int max) {
    int value;

    while (1) {
        printf("%s", message);
        int result = scanf("%d", &value);

        if (result == EOF) {
            exit(0);
        }
        clearBuffer();

        if (result == 1 && value >= min && value <= max) {
            return value;
        }
        printf("Invalid! Enter a whole number from %d to %d.\n", min, max);
    }
}

// ---------- calculations ----------
float dailyKwh(int i) {
    return list[i].watts * list[i].hours / 1000;
}

// Power used while the appliance is switched off
float standbyKwh(int i) {
    return list[i].standbyWatts * (24 - list[i].hours) / 1000;
}

float monthlyKwh(int i) {
    return 30 * (dailyKwh(i) + standbyKwh(i));
}

float peakMonthlyKwh(int i) {
    return 30 * list[i].watts * list[i].peakHours / 1000;
}

float totalMonthly() {
    float sum = 0;
    for (int i = 0; i < count; i++) {
        sum = sum + monthlyKwh(i);
    }
    return sum;
}

float totalPeak() {
    float sum = 0;
    for (int i = 0; i < count; i++) {
        sum = sum + peakMonthlyKwh(i);
    }
    return sum;
}

// Bill from the tariff slabs only
float calcBill(float kwh) {
    float bill = 0;
    float previousLimit = 0;

    for (int i = 0; i < SLABS; i++) {

        // Stop if all electricity has already been charged
        if (kwh <= previousLimit) {
            break;
        }

        float currentLimit;

        // Find where this slab should stop
        if (kwh < limits[i]) {
            currentLimit = kwh;
        } else {
            currentLimit = limits[i];
        }

        // Calculate cost for this slab and add it to the total bill
        bill = bill + (currentLimit - previousLimit) * rates[i];

        // Prepare for the next slab
        previousLimit = limits[i];
    }

    return bill;
}

// Final bill = slab bill + extra charge for peak hour usage
float totalBill() {
    return calcBill(totalMonthly()) + totalPeak() * peakExtraRate;
}

// Share of the bill that belongs to one appliance
float applianceCost(int i) {
    float total = totalMonthly();

    if (total == 0) {
        return 0;
    }

    float averageRate = calcBill(total) / total;
    return monthlyKwh(i) * averageRate + peakMonthlyKwh(i) * peakExtraRate;
}

// ---------- saving and loading data ----------
void saveData() {
    FILE *fp = fopen("appliances.txt", "w");
    if (fp == NULL) {
        printf("Could not save data!\n");
        return;
    }

    fprintf(fp, "%.2f %d\n", budget, count);
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", list[i].name);
        fprintf(fp, "%.2f %.2f %.2f %.2f\n",
                list[i].watts, list[i].hours,
                list[i].peakHours, list[i].standbyWatts);
    }
    fclose(fp);
}

void loadData() {
    FILE *fp = fopen("appliances.txt", "r");
    if (fp == NULL) {
        return;   // no saved data yet
    }

    fscanf(fp, "%f %d", &budget, &count);
    if (count > MAX || count < 0) {
        count = 0;
    }

    for (int i = 0; i < count; i++) {
        fscanf(fp, " %29[^\n]", list[i].name);
        fscanf(fp, "%f %f %f %f",
               &list[i].watts, &list[i].hours,
               &list[i].peakHours, &list[i].standbyWatts);
    }
    fclose(fp);
}

// ---------- menu actions ----------
// Reads all details of one appliance (used by add and edit)
void readAppliance(int index) {
    printf("Name: ");
    scanf(" %29[^\n]", list[index].name);
    clearBuffer();

    list[index].watts = readFloat("Power (watts): ", 1, 10000);
    list[index].hours = readFloat("Daily use (hours): ", 0, 24);
    list[index].peakHours = readFloat("Peak hours used (out of daily use): ", 0, list[index].hours);
    list[index].standbyWatts = readFloat("Standby power (watts, 0 if none): ", 0, 100);
}

void showAppliances() {
    if (count == 0) {
        printf("No appliances yet.\n");
        return;
    }
    printf("\n%-3s %-15s %6s %6s %6s %8s %9s\n",
           "No", "Appliance", "Watts", "Hours", "Peak", "Standby", "Month kWh");
    for (int i = 0; i < count; i++) {
        printf("%-3d %-15s %6.0f %6.1f %6.1f %8.1f %9.2f\n",
               i + 1, list[i].name, list[i].watts, list[i].hours,
               list[i].peakHours, list[i].standbyWatts, monthlyKwh(i));
    }
}

void addAppliance() {
    if (count >= MAX) {
        printf("List is full!\n");
        return;
    }

    readAppliance(count);
    count++;
    saveData();
    printf("Added!\n");
}

void editAppliance() {
    if (count == 0) {
        printf("No appliances yet.\n");
        return;
    }

    showAppliances();
    int number = readInt("Appliance number to edit: ", 1, count);
    readAppliance(number - 1);
    saveData();
    printf("Updated!\n");
}

void deleteAppliance() {
    if (count == 0) {
        printf("No appliances yet.\n");
        return;
    }

    showAppliances();
    int number = readInt("Appliance number to delete: ", 1, count);

    // Move every appliance after it one step to the left
    for (int i = number - 1; i < count - 1; i++) {
        list[i] = list[i + 1];
    }
    count--;
    saveData();
    printf("Deleted!\n");
}

void loadDemo() {
    struct Appliance demo[4] = {
        {"Refrigerator", 150, 10, 4, 0},
        {"Fan",           75, 12, 5, 0},
        {"Television",   100,  4, 4, 3},
        {"Computer",     200,  5, 3, 2}
    };
    count = 0;
    for (int i = 0; i < 4; i++){
        list[count] = demo[i];
        count++;
    }
    saveData();
    printf("Demo appliances loaded.\n");
}

void setBudget() {
    budget = readFloat("Monthly budget (kWh): ", 1, 100000);
    saveData();
}

// Prints the report to screen (stdout) or to a file
void report(FILE *out) {
    float total = totalMonthly();
    float excess = total - budget;

    fprintf(out, "\n===== POWERPILOT REPORT =====\n");
    fprintf(out, "Projected consumption: %.1f kWh\n", total);
    fprintf(out, "Monthly target:        %.1f kWh\n", budget);
    if (excess > 0) {
        fprintf(out, "Excess consumption:    %.1f kWh\n", excess);
    } else {
        fprintf(out, "Within budget by:      %.1f kWh\n", -excess);
    }
    fprintf(out, "Estimated bill:        %.2f\n", totalBill());

    // cost of every appliance
    fprintf(out, "\nCOST PER APPLIANCE:\n");
    for (int i = 0; i < count; i++) {
        fprintf(out, "%-15s %7.1f kWh %9.2f\n",
                list[i].name, monthlyKwh(i), applianceCost(i));
    }

    // sort appliance numbers by monthly use (highest first)
    int order[MAX];
    for (int i = 0; i < count; i++) {
        order[i] = i;
    }
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (monthlyKwh(order[j]) < monthlyKwh(order[j + 1])) {
                int temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }

    fprintf(out, "\nTOP CONSUMERS:\n");
    for (int i = 0; i < count && i < 3; i++) {
        fprintf(out, "%d. %s (%.1f kWh)\n", i + 1,
                list[order[i]].name, monthlyKwh(order[i]));
    }

    if (excess > 0) {
        fprintf(out, "\nReduce your usage to meet the target.\n");
    } else {
        fprintf(out, "\nYou are within budget. Keep it up!\n");
    }
}

void saveReport() {
    if (count == 0) {
        printf("Add appliances first.\n");
        return;
    }

    FILE *fp = fopen("powerpilot_report.txt", "w");
    if (fp == NULL) {
        printf("Could not create the file!\n");
        return;
    }
    report(fp);
    fclose(fp);
    printf("Report saved to powerpilot_report.txt\n");
}

// Saves the appliance list so it can be opened in Excel
void exportCsv() {
    if (count == 0) {
        printf("Add appliances first.\n");
        return;
    }

    FILE *fp = fopen("appliances.csv", "w");
    if (fp == NULL) {
        printf("Could not create the file!\n");
        return;
    }

    fprintf(fp, "Name,Watts,Hours,PeakHours,StandbyWatts,MonthlyKWh,MonthlyCost\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s,%.0f,%.1f,%.1f,%.1f,%.2f,%.2f\n",
                list[i].name, list[i].watts, list[i].hours,
                list[i].peakHours, list[i].standbyWatts,
                monthlyKwh(i), applianceCost(i));
    }
    fclose(fp);
    printf("Exported to appliances.csv\n");
}

// ---------- monthly history ----------
void saveMonth() {
    if (count == 0) {
        printf("Add appliances first.\n");
        return;
    }

    char month[20];
    printf("Month name (no spaces, e.g. Jan-2026): ");
    scanf("%19s", month);
    clearBuffer();

    FILE *fp = fopen("history.txt", "a");
    if (fp == NULL) {
        printf("Could not save history!\n");
        return;
    }
    fprintf(fp, "%s %.1f %.2f\n", month, totalMonthly(), totalBill());
    fclose(fp);
    printf("Month saved to history.\n");
}

void viewHistory() {
    FILE *fp = fopen("history.txt", "r");
    if (fp == NULL) {
        printf("No history yet.\n");
        return;
    }

    char month[20];
    float kwh, bill;
    float previousKwh = 0;

    printf("\n%-12s %9s %9s %9s\n", "Month", "kWh", "Bill", "Change");
    while (fscanf(fp, "%19s %f %f", month, &kwh, &bill) == 3) {
        if (previousKwh > 0) {
            float change = (kwh - previousKwh) / previousKwh * 100;
            printf("%-12s %9.1f %9.2f %+8.1f%%\n", month, kwh, bill, change);
        } else {
            printf("%-12s %9.1f %9.2f %9s\n", month, kwh, bill, "-");
        }
        previousKwh = kwh;
    }
    fclose(fp);
}

// ---------- main ----------
int main() {
    int choice;

    loadData();   // bring back saved appliances and budget

    do {
        printf("\n====|| POWERPILOT ||====\n");

        printf(" 1. Add Appliance\n");
        printf(" 2. View Appliances\n");
        printf(" 3. Edit Appliance\n");
        printf(" 4. Delete Appliance\n");
        printf(" 5. Set Monthly Budget\n");
        printf(" 6. Show Report\n");
        printf(" 7. Save Report To .txt File\n");
        printf(" 8. Export Appliances To .csv File\n");
        printf(" 9. Save This Month To History\n");
        printf("10. View History\n");
        printf("11. Load Demo Data\n");
        printf(" 0. Exit\n\n");

        choice = readInt("Choice: ", 0, 11);

        if      (choice == 1) addAppliance();
        else if (choice == 2) showAppliances();
        else if (choice == 3) editAppliance();
        else if (choice == 4) deleteAppliance();
        else if (choice == 5) setBudget();

        else if (choice == 6) {
            if (count == 0) {
                printf("Add Appliances First.\n");
            } else {
                report(stdout);
            }
        }

        else if (choice == 7) saveReport();
        else if (choice == 8) exportCsv();
        else if (choice == 9) saveMonth();
        else if (choice == 10) viewHistory();
        else if (choice == 11) loadDemo();

    } while (choice != 0);

    printf("Goodbye!\n");
    return 0;
}