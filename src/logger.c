#include "logger.h"

#include <stdio.h>
#include <time.h>

static FILE *g_log_file = NULL;

int logger_init(const char *path) {
    g_log_file = fopen(path, "w");
    if (!g_log_file) {
        return -1;
    }

    setvbuf(g_log_file, NULL, _IOLBF, 0);
    log_line("=== Log de corrida PitWall iniciado ===");
    return 0;
}

void logger_close(void) {
    if (!g_log_file) {
        return;
    }
    log_line("=== Log de corrida PitWall finalizado ===");
    fclose(g_log_file);
    g_log_file = NULL;
}

void log_line(const char *fmt, ...) {
    va_list args;

    if (!g_log_file) {
        return;
    }

    va_start(args, fmt);
    vfprintf(g_log_file, fmt, args);
    va_end(args);

    fputc('\n', g_log_file);
    fflush(g_log_file);
}

void log_lap(int lap, const char *fmt, ...) {
    va_list args;

    if (!g_log_file) {
        return;
    }

    fprintf(g_log_file, "[VOLTA %02d] ", lap);

    va_start(args, fmt);
    vfprintf(g_log_file, fmt, args);
    va_end(args);

    fputc('\n', g_log_file);
    fflush(g_log_file);
}
