#include <stdio.h>   // printf
#include <time.h>    // time_t, time(), struct tm, mktime(), difftime()
#include <unistd.h>  // sleep()

int main() {
    /*
     * struct tm represents a calendar date.
     * Important quirks:
     * - tm_year = years since 1900
     * - tm_mon  = months since January (0–11)
     */
    struct tm target = {0};
    target.tm_year = 2026 - 1900; // Jan 1, 2026
    target.tm_mon  = 0;           // January
    target.tm_mday = 1;           // 1st

    // Convert calendar time → Unix timestamp (seconds since 1970)
    time_t target_time = mktime(&target);

    while (1) {
        // Current time from the OS
        time_t now = time(NULL);

        // Difference in seconds between now and 2026
        double diff = difftime(target_time, now);

        // Stop once we hit 2026
        if (diff <= 0) {
            printf("🎉 Welcome to 2026.\n");
            break;
        }

        /*
         * Break total seconds into human-readable units.
         * No libraries. Just division and modulo.
         */
        int days    = diff / 86400;
        int hours   = ((int)diff % 86400) / 3600;
        int minutes = ((int)diff % 3600) / 60;
        int seconds = (int)diff % 60;

        // ANSI escape codes: clear screen + move cursor to top
        printf("\033[2J\033[H");
        printf("Countdown to 2026:\n");
        printf("%d days %02d:%02d:%02d\n",
               days, hours, minutes, seconds);

        // Sleep instead of busy-waiting like a heathen
        sleep(1);
    }

    return 0;
}
