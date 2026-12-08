# ⚡ PowerPilot

A console-based household electricity manager written in C.

PowerPilot shows how much electricity your appliances use, estimates your bill with real tariff slabs, tracks your usage month by month, and tells you which appliances cost the most.

## Features

**Appliance management**
- Add, view, edit and delete appliances
- Input validation (rejects letters, negative values and hours above 24)
- Data is saved automatically and reloaded the next time you open the program

**Calculations**
- Daily and monthly energy use (kWh)
- Standby power for the hours an appliance is switched off
- Electricity bill estimate using tariff slabs
- Extra charge for usage during peak hours
- Cost per appliance and top 3 consumers

**Reports and data**
- Monthly budget with over/under-budget report
- Save the report as a `.txt` file
- Export the appliance list as a `.csv` file (opens in Excel)
- Monthly history with % change compared to the previous month
- Demo data for quick testing

## How It Works

```
Daily kWh    = (Watts × Hours) / 1000
Standby kWh  = (Standby Watts × (24 − Hours)) / 1000
Monthly kWh  = 30 × (Daily kWh + Standby kWh)
```

The bill is calculated slab by slab. Each block of units is charged at its own rate:

| Slab (kWh) | Rate per unit |
|------------|---------------|
| 0 – 75     | 5.26  |
| 76 – 200   | 7.20  |
| 201 – 300  | 7.59  |
| 301 – 400  | 8.02  |
| 401 – 600  | 12.67 |
| Above 600  | 14.61 |

```
Final bill = Slab bill + (Peak kWh × Peak extra rate)
```

The peak extra rate is set to `2.0` in the code. Change `peakExtraRate` to match your own tariff.

## Concepts Used

- Structs and arrays
- Functions and global variables
- Loops, conditions and bubble sort
- Input validation with `scanf` return values
- File handling (`fopen`, `fprintf`, `fscanf`, `fclose`)
- One `report()` function that prints to the screen or to a file using `FILE *`

## Getting Started

### Requirements

- A C compiler such as GCC

### Compile and Run

```bash
gcc powerpilot.c -o powerpilot
./powerpilot
```

On Windows, run `powerpilot` instead of `./powerpilot`.

## Menu

```
====|| POWERPILOT ||====
 1. Add Appliance
 2. View Appliances
 3. Edit Appliance
 4. Delete Appliance
 5. Set Monthly Budget
 6. Show Report
 7. Save Report To .txt File
 8. Export Appliances To .csv File
 9. Save This Month To History
10. View History
11. Load Demo Data
 0. Exit
```

## Demo

Choose option 11 (Load Demo Data), then option 6 (Show Report):

```
===== POWERPILOT REPORT =====
Projected consumption: 116.9 kWh
Monthly target:        300.0 kWh
Within budget by:      183.1 kWh
Estimated bill:        814.97

COST PER APPLIANCE:
Refrigerator        45.0 kWh    304.01
Fan                 27.0 kWh    183.31
Television          13.8 kWh    106.19
Computer            31.1 kWh    221.46

TOP CONSUMERS:
1. Refrigerator (45.0 kWh)
2. Computer (31.1 kWh)
3. Fan (27.0 kWh)

You are within budget. Keep it up!
```

Set the budget to 100 kWh (option 5) to see the over-budget message.

## Files

| File | Purpose |
|------|---------|
| `powerpilot.c` | Source code |
| `appliances.txt` | Saved appliances and budget (created automatically) |
| `powerpilot_report.txt` | Saved report (menu option 7) |
| `appliances.csv` | Excel export (menu option 8) |
| `history.txt` | Monthly history (menu option 9) |

To reset the program, delete `appliances.txt` and `history.txt`.

## Future Improvements

- Editable tariff slabs from the menu
- Recommendations on which appliances to reduce
- Live readings from an ESP32 and a current sensor
- A GUI or web dashboard with charts
- Predicting next month's bill from history

## Author

**Sadman Sakib** — [GitHub](https://github.com/luminary39)