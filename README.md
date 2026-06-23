# Sorting Visualizer

A real-time sorting algorithm visualizer built in C++ using SDL2. Watch popular sorting algorithms come to life with interactive controls for speed, pause, and algorithm switching.

## Demo

![Sorting Visualizer Demo](demo.png)

## Features

- Visualizes 5 sorting algorithms in real time
- Color coded bars — white (unsorted), red (comparing), green (done)
- Adjustable speed control
- Pause and resume at any point
- Reshuffle and restart instantly
- Dynamic window title showing current algorithm, speed, and state

## Algorithms

| Algorithm      | Time Complexity | Space Complexity |
|----------------|----------------|-----------------|
| Bubble Sort    | O(n²)          | O(1)            |
| Selection Sort | O(n²)          | O(1)            |
| Insertion Sort | O(n²)          | O(1)            |
| Merge Sort     | O(n log n)     | O(n)            |
| Quick Sort     | O(n log n) avg | O(log n)        |

## Tech Stack

- **Language:** C++
- **Graphics Library:** SDL2
- **Build Tool:** g++ (MinGW-w64)

## Build and Run

### Prerequisites
- g++ compiler (MinGW-w64)
- SDL2 library

### On Windows (MSYS2)
```bash
# Install SDL2
pacman -S mingw-w64-x86_64-SDL2

# Clone the repo
git clone https://github.com/YOUR_USERNAME/SortingVisualizer.git
cd SortingVisualizer

# Compile
g++ main.cpp -lmingw32 -lSDL2main -lSDL2 -mwindows -o visualizer.exe

# Run
./visualizer.exe
```

## Controls

| Key        | Action                    |
|------------|---------------------------|
| `1`        | Bubble Sort               |
| `2`        | Selection Sort            |
| `3`        | Insertion Sort            |
| `4`        | Merge Sort                |
| `5`        | Quick Sort                |
| `R`        | Reshuffle array           |
| `Space`    | Pause / Resume            |
| `↑`        | Increase speed            |
| `↓`        | Decrease speed            |

## Implementation Details

Each sorting algorithm is implemented as a class inheriting from a base `SortingAlgorithm` class. Instead of running the full sort at once, each algorithm exposes a `step()` function that performs one unit of work per frame — enabling smooth real-time animation at ~60fps.

The visualizer uses a step-based state machine pattern, modern C++ random number generation (`std::mt19937` with `std::random_device`), and iterative implementations of Merge Sort and Quick Sort using explicit stacks to avoid recursion.