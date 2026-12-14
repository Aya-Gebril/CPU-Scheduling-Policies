# CPU Scheduling Policies
## Project Description
This project implements and simulates eight CPU scheduling algorithms. It supports generating execution traces and calculating scheduling statistics for different processes.

## Implemented Algorithms
1. **FCFS**: First Come First Served
2. **RR**: Round Robin
3. **SPN**: Shortest Process Next
4. **SRT**: Shortest Remaining Time
5. **HRRN**: Highest Response Ratio Next
6. **FB-1**: Feedback Scheduling with a time quantum of 1
7. **FB-2i**: Feedback Scheduling with increasing time quantum
8. **Aging**: Priority-based scheduling with dynamic priority updates

## Compilation (to run the program)
Open terminal and run:
```bash
make
```
This compiles `main.cpp` and generates an executable named `lab6`.

To remove the generated executable:
```bash
make clean
```

## Running the Program
Run the executable using:
```bash
./lab6
```

You can also provide input through a text file as:
```bash
./lab6 < input.txt
```

## Input Format
The input consists of:
1. **Mode:** `trace` or `stats`.
2. **Algorithm(s):** Comma-separated algorithm IDs. Algorithms that require a quantum use the format `ID-Quantum`.
3. **Last Instant:** The simulation time limit.
4. **Number of Processes:** Total number of processes.
5. **Process Information:** Each process is specified on a separate line.

###### For regular scheduling algorithms, each process line contains:
```text
ProcessName,ArrivalTime,ServiceTime
```

###### For Aging, each process line contains:
```text
ProcessName,ArrivalTime,Priority
```

## Output
- **Trace Mode:** Displays a timeline showing when each process is running (`*`) or waiting (`.`).
- **Stats Mode:** Displays process arrival times, service times, finish times, turnaround times, normalized turnaround times, and their averages.

## GitHub repo link : 
https://github.com/Aya-Gebril/CPU-Scheduling-Policies

## Team Members
- Aya Mosaad Gebril (ID: 9694)
- Renad Mohammed Abouelkasem (ID: 9774)