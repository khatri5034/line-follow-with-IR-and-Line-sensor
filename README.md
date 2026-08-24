# Line Follower with Obstacle Detection

A multithreaded C program for the Raspberry Pi that monitors an IR line sensor and an IR obstacle sensor in parallel, reporting in real time whether the robot is on/off a line and whether an obstacle is blocking its path.

## How it works

- Two GPIO inputs are configured: a **line sensor** (GPIO 17) that detects black line vs. white surface, and an **obstacle sensor** (GPIO 23) that detects objects ahead. Both sensors are active-low.
- Two independent `pthread` threads (`line_thread`, `infrared_thread`) continuously poll their sensor and update shared, `volatile` state variables — so neither sensor read blocks the other.
- The main loop reads the shared state and prints the current status every ~200ms:

```
On Line | No Obstacle
Off Line | Obstacle Detected
```

- A `SIGINT` handler (`Ctrl+C`) stops the loop and shuts down `pigpio` cleanly.

A demo video (`line_obstacle.mp4`) and the assignment write-ups (`CSC615 - Follow in Line but Stop.pdf`, `assignment4.pdf`) are included in this repo.

## Hardware

- Raspberry Pi with `pigpio` installed
- IR line sensor → GPIO 17
- IR obstacle/proximity sensor → GPIO 23

## Project layout

| File | Purpose |
|---|---|
| `main.c` | Sets up GPIO, spawns sensor threads, runs the status-reporting loop |
| `Thread_Logic.c` / `.h` | Pin definitions, shared sensor state, and the two sensor-polling thread functions |
| `Makefile` | Build configuration |

## Build & run

```bash
make            # compiles to ./followLine
sudo ./followLine
```

Run `make clean` to remove build artifacts.

## Author

Kiran Khatri — CSC 615, San Francisco State University
