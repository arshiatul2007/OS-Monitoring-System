# CPU and Memory Usage Monitor

## 1. Introduction

The CPU and Memory Usage Monitor is a Linux-based system monitoring project developed using the C programming language.

It helps users observe important system resources such as CPU utilisation, RAM consumption, system uptime, and running processes through a terminal-based display.

This project demonstrates important Operating System concepts, including process management, CPU scheduling, memory management, and process identification.

## 2. Objectives

- To understand CPU and memory management in an Operating System.
- To display CPU model information.
- To monitor CPU utilisation in percentage.
- To display used and total RAM.
- To display system uptime.
- To list running processes with their Process IDs (PID).
- To understand process states and memory consumption.

## 3. Technologies Used

- **Programming Language:** C
- **Operating System:** Linux
- **Compiler:** GCC
- **System Information:** Linux `/proc` filesystem
- **Libraries:** stdio.h, stdlib.h, string.h, unistd.h, dirent.h, ctype.h

## 4. Features

### CPU Information
Displays the CPU model and processor details.

### System Uptime
Shows how long the computer has been running in hours and minutes.

### CPU Usage
Displays CPU utilisation as a percentage.

### Memory Usage
Displays the amount of RAM used and the total available RAM.

### Process Monitoring
Displays a list of processes with:
- PID (Process ID)
- Process Name
- Process State
- Memory Consumption

### Real-Time Monitoring
Refreshes the terminal display every second to show updated system information.

## 5. Operating System Concepts

This project demonstrates the following OS concepts:

1. **Process Management:** Observing processes currently running in the system.
2. **Process Identification:** Using PID to identify individual processes.
3. **Process States:** Understanding the different states of a process.
4. **CPU Management:** Monitoring processor utilisation.
5. **Memory Management:** Observing RAM consumption.
6. **Linux `/proc` Filesystem:** Reading system and process information.

## 6. Expected Outcome

The project provides a simple terminal-based monitoring system that helps users understand CPU utilisation, RAM consumption, system uptime, and running processes.

It connects practical system monitoring with fundamental Operating System concepts.

## 7. Conclusion

The CPU and Memory Usage Monitor demonstrates how an Operating System manages CPU, memory, and processes. By using the Linux `/proc` filesystem and C programming, the project provides a practical understanding of system-resource monitoring.

---

**Project:** CPU and Memory Usage Monitor  
**Department:** Computer Science and Engineering  
**Institution:** BMS Institute of Technology & Management
