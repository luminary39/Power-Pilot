# ⚡ PowerPilot

A simple console-based household electricity manager written in C.

PowerPilot helps you see how much electricity your appliances use, compare it against a monthly budget, and save the result as a text report.

## Features

- Add appliances with name, power (watts) and daily usage (hours)
- View all appliances with daily and monthly consumption
- Set a monthly electricity budget (kWh)
- Generate a report showing projected usage vs. budget
- Save the report to a `.txt` file
- Load demo data for quick testing

## How It Works

Energy use is calculated with two simple formulas:

```
Daily kWh   = (Watts × Hours) / 1000
Monthly kWh = 30 × Daily kWh
```

The report adds up the monthly kWh of every appliance and compares the total with your budget.

## Concepts Used

- Structs and arrays
- Functions and global variables
- Loops and conditions (`for`, `do...while`, `if...else`)
- Formatted input and output (`printf`, `scanf`)
- File handling (`fopen`, `fprintf`, `fclose`)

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
3. Set Monthly Budget
4. Show Report
5. Load Demo Data
6. Save Report To .txt File
0. Exit
```

## Demo

Load the demo data (option 5), then show the report (option 4):

| Appliance    | Power | Daily use |
|--------------|-------|-----------|
| Refrigerator | 150 W | 10 hours  |
| Fan          | 75 W  | 12 hours  |
| Television   | 100 W | 4 hours   |
| Computer     | 200 W | 5 hours   |

Output with the default budget of 300 kWh:

```
===== POWERPILOT REPORT =====
Projected consumption: 114.0 kWh
Monthly target:        300.0 kWh
Within budget by:      186.0 kWh
You are within budget. Keep it up!
```

Try setting the budget to 100 kWh (option 3) to see the over-budget message.

## Project Structure

```
PowerPilot/
├── powerpilot.c
├── README.md
└── powerpilot_report.txt   (created when you save a report)
```

## Future Improvements

- Estimate the electricity bill using tariff slabs
- Rank the highest-consuming appliances
- Recommend which appliances to reduce
- Delete or edit appliances
- Save and load appliance data between runs

## Author

**Sadman Sakib** — [GitHub](https://github.com/luminary39)
