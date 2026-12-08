#include <stdio.h>

#define MAX 20

struct Appliance {
    char name[30];
    float watts;
    float hours;   // daily use
};

struct Appliance list[MAX];
int count = 0;
float budget = 300;   // monthly budget in kWh

// ---------- calculations ----------
float dailyKwh(int i) {
    return list[i].watts * list[i].hours / 1000;
}

float monthlyKwh(int i) {
    return 30 * dailyKwh(i);
}

float totalMonthly() {
    float sum = 0;
    for (int i = 0; i < count; i++) {
        sum = sum + monthlyKwh(i);
    }
    return sum;
}

// ---------- menu actions ----------
void addAppliance() {
    if (count >= MAX) {
        printf("List is full!\n");
        return;
    }

    printf("Name: ");
    scanf(" %29[^\n]", list[count].name);
    printf("Power (watts): ");
    scanf("%f", &list[count].watts);
    printf("Daily use (hours): ");
    scanf("%f", &list[count].hours);
    count++;
    printf("Added!\n");
}

void loadDemo() {
    struct Appliance demo[4] = {
        {"Refrigerator", 150, 10},
        {"Fan",           75, 12},
        {"Television",   100,  4},
        {"Computer",     200,  5}
    };
    count = 0;
    for (int i = 0; i < 4; i++) {
        list[count] = demo[i];
        count++;
    }
    printf("Demo appliances loaded.\n");
}

void showAppliances() {
    if (count == 0) {
        printf("No appliances yet.\n");
        return;
    }
    printf("\n%-15s %6s %6s %9s %9s\n",
           "Appliance", "Watts", "Hours", "Daily kWh", "Month kWh");
    for (int i = 0; i < count; i++) {
        printf("%-15s %6.0f %6.1f %9.2f %9.2f\n",
               list[i].name, list[i].watts, list[i].hours, dailyKwh(i), monthlyKwh(i));
    }
}

void setBudget() {
    printf("Monthly budget (kWh): ");
    scanf("%f", &budget);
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
        fprintf(out, "Reduce your usage to meet the target.\n");
    } else {
        fprintf(out, "Within budget by:      %.1f kWh\n", -excess);
        fprintf(out, "You are within budget. Keep it up!\n");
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

// ---------- main ----------
int main() {
    int choice;

    do {
        printf("\n====|| POWERPILOT ||====\n");
        printf("1. Add Appliance\n");
        printf("2. View Appliances\n");
        printf("3. Set Monthly Budget\n");
        printf("4. Show Report\n");
        printf("5. Load Demo Data\n");
        printf("6. Save Report To .txt File\n");
        printf("0. Exit\n\n");

        printf("Choice: ");
        scanf("%d", &choice);

        if      (choice == 1) addAppliance();
        else if (choice == 2) showAppliances();
        else if (choice == 3) setBudget();
        else if (choice == 4) {
            if (count == 0) printf("Add appliances first.\n");
            else report(stdout);
        }
        else if (choice == 5) loadDemo();
        else if (choice == 6) saveReport();

    } while (choice != 0);

    printf("Goodbye!\n");
    return 0;
}