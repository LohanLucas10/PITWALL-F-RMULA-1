#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "dashboard.h"
#include "logger.h"
#include "race.h"

static void sleep_ms(int ms) {
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    usleep((useconds_t)ms * 1000);
#endif
}

int main(void) {
    RaceState race;

    srand((unsigned int)time(NULL));

    if (logger_init("logs/race_log.txt") != 0) {
        fprintf(stderr, "falha ao abrir logs/race_log.txt\n");
        return 1;
    }

    race_init(&race, 30);
    dashboard_init();
    log_line("PitWall iniciado com %d pilotos", MAX_DRIVERS);

    while (!race_is_finished(&race)) {
        race_step(&race);
        dashboard_render(&race);
        sleep_ms(race_frame_delay_ms(&race));
    }

    dashboard_render(&race);
    dashboard_close();
    log_line("PitWall finalizado");
    logger_close();
    return 0;
}
