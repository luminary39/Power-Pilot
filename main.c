#include <stdio.h>

#define MAX 20
#define SLABS 6

struct Appliance {
    char name[30];
    float watts;
    float hours;      // daily use
    int essential;    // 1 = essential, 0 = nonessential
};

struct Appliance list[MAX];
int count = 0;               // appliance counter global variable
float budget = 300;         // monthly budget in kWh

// Tariff slabs (editable - based on gov data I collected)
float limits[SLABS] = {75, 200, 300, 400, 600, 1000000};
float rates[SLABS]  = {5.26, 7.20, 7.59, 8.02, 12.67, 14.61};

// ---------- calculations ----------
float dailyKwh(int i)
    {
        return list[i].watts * list[i].hours / 1000;
    }
float monthlyKwh(int i)
    {
        return 30 * dailyKwh(i);
    }

float totalMonthly() {
    float sum = 0;
    for (int i = 0; i < count; i++)
    {
        sum += monthlyKwh(i);
    }
    return sum;
}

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

// ---------- menu actions ----------
void addAppliance() {
    if (count >= MAX)
    {
        printf("List is full!\n");
        return;
    }

    printf("Name: ");
    scanf(" %29[^\n]", list[count].name);
    printf("Power (watts): ");
    scanf("%f", &list[count].watts);
    printf("Daily use (hours): ");
    scanf("%f", &list[count].hours);
    printf("Essential? (1 = yes, 0 = no): ");
    scanf("%d", &list[count].essential);
    count++;
    printf("Added!\n");
}

void loadDemo() {
    struct Appliance demo[4] = {
        {"Refrigerator", 150, 10, 1},
        {"Fan",           75, 12, 0},
        {"Television",   100,  4, 0},
        {"Computer",     200,  5, 0}
    };
    count = 0;
    for (int i = 0; i < 4; i++){
    list[count] = demo[i];
    count++;}
    printf("Demo appliances loaded.\n");
}

void showAppliances() {
    if (count == 0){
        printf("No appliances yet.\n");
        return;
    }
    printf("\n%-15s %6s %6s %9s %9s\n",
           "Appliance", "Watts", "Hours", "Daily kWh", "Month kWh");
    for (int i = 0; i < count; i++){
        printf("%-15s %6.0f %6.1f %9.2f %9.2f\n",
               list[i].name, list[i].watts, list[i].hours, dailyKwh(i), monthlyKwh(i));
    }
}

void setBudget() {
    printf("Monthly budget (kWh): ");
    scanf("%f", &budget);
}

void editTariff() {
    for (int i = 0; i < SLABS - 1; i++) {
        printf("Slab %d upper limit (kWh): ", i + 1);
        scanf("%f", &limits[i]);
        printf("Slab %d rate per kWh: ", i + 1);
        scanf("%f", &rates[i]);
    }
    printf("Last slab (above %.0f kWh) rate: ", limits[SLABS - 2]);
    scanf("%f", &rates[SLABS - 1]);
}

// Prints the report to any output: screen (stdout) or a file
void report(FILE *out) {
    float total = totalMonthly();
    float excess = total - budget;

    fprintf(out, "\n===== POWERPILOT REPORT =====\n");
    fprintf(out, "Projected consumption: %.1f kWh\n", total);
    fprintf(out, "Monthly target:        %.1f kWh\n", budget);
    if (excess > 0) fprintf(out, "Excess consumption:    %.1f kWh\n", excess);
    else            fprintf(out, "Within budget by:      %.1f kWh\n", -excess);
    fprintf(out, "Estimated bill:        %.2f\n", calcBill(total));

    // sort appliance indexes by monthly use (highest first)
    int order[MAX];
    for (int i = 0; i < count; i++) order[i] = i;
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - 1 - i; j++)
            if (monthlyKwh(order[j]) < monthlyKwh(order[j + 1])) {
                int t = order[j];
                order[j] = order[j + 1];
                order[j + 1] = t;
            }

    fprintf(out, "\nTOP CONSUMERS:\n");
    for (int i = 0; i < count && i < 3; i++)
        fprintf(out, "%d. %s (%.1f kWh)\n", i + 1,
                list[order[i]].name, monthlyKwh(order[i]));

    fprintf(out, "\nRECOMMENDATION:\n");
    if (excess <= 0) {
        fprintf(out, "You are within budget. Keep it up!\n");
        return;
    }

    // greedy: cut the biggest nonessential loads first
    for (int i = 0; i < count && excess > 0; i++) {
        int k = order[i];
        if (list[k].essential) continue;
        float cut = monthlyKwh(k) < excess ? monthlyKwh(k) : excess;
        float hoursCut = cut / (30 * list[k].watts / 1000);
        fprintf(out, "- Reduce %s by %.1f hrs/day (saves %.1f kWh)\n",
                list[k].name, hoursCut, cut);
        excess -= cut;
    }
    if (excess > 0)
        fprintf(out, "Essential appliances alone exceed the budget by %.1f kWh.\n",
                excess);
}

void saveReport() {
    if (count == 0) { printf("Add appliances first.\n"); return; }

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
        printf("2. View Appliance\n");
        printf("3. Set Monthly Budget\n");
        printf("4. Edit Tariff Slabs\n");
        printf("5. Show Report\n");
        printf("6. Load Demo Data\n");
        printf("7. Save Report To .txt File\n");
        printf("0. Exit.\n\n");


        printf("Choice: ");
        scanf("%d", &choice);

        if      (choice == 1) addAppliance();
        else if (choice == 2) showAppliances();
        else if (choice == 3) setBudget();
        else if (choice == 4) editTariff();
        else if (choice == 5) {
            if (count == 0)
            {
                printf("Add Appliances First.\n");
            }
            else
            {
                report(stdout); // this will show report on terminal
            }
        }
        else if (choice == 6) loadDemo();
        else if (choice == 7) saveReport();
    } while (choice != 0);

    printf("Goodbye!\n");
    return 0;
}