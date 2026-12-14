# CPU Scheduling

CPU Scheduling is a program that schedules processes on a CPU using 8 different algorithms. It prints the output in two modes: a trace table and a stats table.

### Trace

```text
FCFS  0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 
------------------------------------------------
A     |*|*|*| | | | | | | | | | | | | | | | | | 
B     | | |.|*|*|*|*|*|*| | | | | | | | | | | | 
C     | | | | |.|.|.|.|.|*|*|*|*| | | | | | | | 
D     | | | | | | |.|.|.|.|.|.|.|*|*|*|*|*| | | 
E     | | | | | | | | |.|.|.|.|.|.|.|.|.|.|*|*| 
------------------------------------------------
```

### Stats

```text
RR-2
Process    |  A  |  B  |  C  |  D  |  E  |
Arrival    |  0  |  2  |  4  |  6  |  8  |
Service    |  3  |  6  |  4  |  5  |  2  | Mean|
Finish     |  5  | 17  | 13  | 20  | 15  |-----|
Turnaround |  5  | 15  |  9  | 14  |  7  |10.00|
NormTurn   | 1.67| 2.50| 2.25| 2.80| 3.50| 2.54|
```

## Table of Contents

- [Algorithms](#algorithms)
- [Usage](#usage)

## Algorithms

1. FCFS (First Come First Serve)
2. RR (Round Robin)
3. SPN (Shortest Process Next)
4. SRT (Shortest Remaining Time)
5. HRRN (Highest Response Ratio Next)
6. FB-1 (Feedback where all queues have q=1)
7. FB-2i (Feedback where all queues have q=2<sup>i</sup>)
8. Aging

### Tech Stack

- **C++**

## Usage

To compile the source code, run:
```bash
make build
```

To run the program with an input file, run:
```bash
make run FILE=FILENAME
```

To compare the program output with an expected output file, run:
```bash
make test Input=InputName Output=OutputName
```