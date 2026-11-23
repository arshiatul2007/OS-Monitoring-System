#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <ctype.h>

void showSystem() {
    char model[256] = "unknown", line[256];
    double up;
    FILE *f = fopen("/proc/uptime", "r");
    fscanf(f, "%lf", &up);
    fclose(f);
    f = fopen("/proc/cpuinfo", "r");
    while (fgets(line, sizeof(line), f))
        if (strncmp(line, "model name", 10) == 0) {
            strcpy(model, strchr(line, ':') + 2);
            model[strcspn(model, "\n")] = 0;
            break;
        }
    fclose(f);
    int s = (int)up;
    printf("CPU: %s\nUptime: %dh %dm\n", model, s / 3600, (s % 3600) / 60);
}

void showCPU() {
    static long pIdle = 0, pTotal = 0;
    long u, n, s, i, w, irq, sirq;
    FILE *f = fopen("/proc/stat", "r");
    fscanf(f, "cpu %ld %ld %ld %ld %ld %ld %ld", &u, &n, &s, &i, &w, &irq, &sirq);
    fclose(f);
    long idle = i + w, total = u + n + s + i + w + irq + sirq;
    long dT = total - pTotal, dI = idle - pIdle;
    if (dT > 0) printf("CPU Usage: %.1f%%\n", (dT - dI) * 100.0 / dT);
    pIdle = idle; pTotal = total;
}

void showMemory() {
    long total = 0, avail = 0;
    char line[128];
    FILE *f = fopen("/proc/meminfo", "r");
    while (fgets(line, sizeof(line), f)) {
        sscanf(line, "MemTotal: %ld kB", &total);
        sscanf(line, "MemAvailable: %ld kB", &avail);
    }
    fclose(f);
    printf("RAM: %ld / %ld MB used\n", (total - avail) / 1024, total / 1024);
}

void showProcesses() {
    DIR *d = opendir("/proc");
    struct dirent *e;
    int count = 0;
    printf("\n%-8s %-25s %-6s %s\n", "PID", "NAME", "STATE", "MEM(MB)");
    while ((e = readdir(d)) && count < 15) {
        if (!isdigit(e->d_name[0])) continue;
        char path[64], name[256];
        char state;
        int pid;
        long size = 0, rss = 0;
        snprintf(path, sizeof(path), "/proc/%s/stat", e->d_name);
        FILE *f = fopen(path, "r");
        if (!f) continue;
        fscanf(f, "%d (%255[^)]) %c", &pid, name, &state);
        fclose(f);
        snprintf(path, sizeof(path), "/proc/%s/statm", e->d_name);
        f = fopen(path, "r");
        if (f) { fscanf(f, "%ld %ld", &size, &rss); fclose(f); }
        printf("%-8d %-25s %-6c %ld\n", pid, name, state,
               rss * sysconf(_SC_PAGESIZE) / 1024 / 1024);
        count++;
    }
    closedir(d);
}

int main() {
    showCPU();                 // prime the counters
    while (1) {
        sleep(1);
        system("clear");
        showSystem();
        showCPU();
        showMemory();
        showProcesses();
    }
    return 0;
}
