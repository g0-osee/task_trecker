#include "stats.h"
#include "storage.h"
#include <stdio.h>
#include <time.h>

void show_daily_stats() {
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);

    int tasks = get_task_count(now);
    printf("Сегодня (%02d.%02d.%d): %d задач\n",
        tm_info->tm_mday, tm_info->tm_mon + 1, tm_info->tm_year + 1900, tasks);
}

void show_weekly_stats() {
    time_t now = time(NULL);
    struct tm tm_info = *localtime(&now);

    tm_info.tm_mday -= (tm_info.tm_wday == 0) ? 6 : tm_info.tm_wday - 1;
    time_t week_start = mktime(&tm_info);

    uint32_t total_tasks, total_days;
    get_range_data(week_start, now, &total_tasks, &total_days);

    printf("За неделю: %d задач за %d дней\n", total_tasks, total_days);
    printf("Среднее: %.1f задач/день\n", total_days > 0 ? (float)total_tasks / total_days : 0);
}

void show_monthly_stats() {
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);

    int year = tm_info->tm_year + 1900;
    int month = tm_info->tm_mon + 1;

    uint8_t month_totals[12] = { 0 };
    get_year_data(year, month_totals);

    int days_passed = tm_info->tm_mday;
    int total_tasks = month_totals[month - 1];

    printf("За месяц: %d задач за %d дней\n", total_tasks, days_passed);
    printf("Среднее: %.1f задач/день\n", days_passed > 0 ? (float)total_tasks / days_passed : 0);
}

void show_yearly_stats() {
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);

    int year = tm_info->tm_year + 1900;

    uint8_t month_totals[12] = { 0 };
    get_year_data(year, month_totals);

    int total_tasks = 0;
    for (int i = 0; i < 12; i++) {
        total_tasks += month_totals[i];
    }

    printf("За год %d: %d задач\n", year, total_tasks);
    printf("Среднее: %.1f задач/месяц\n", total_tasks / 12.0);

    for (int i = 0; i < 12; i++) {
        if (month_totals[i] > 0) {
            printf("%02d/%d: %d задач\n", i + 1, year, month_totals[i]);
        }
    }
}

void show_custom_stats() {
    printf("Функция в разработке...\n");
}