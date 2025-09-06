#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE* data_file = NULL;
static const char* filename = NULL;

int init_storage(const char* fname) {
    filename = fname;
    data_file = fopen(filename, "rb+");
    if (!data_file) {
        data_file = fopen(filename, "wb+");
        if (!data_file) return 0;
    }
    return 1;
}

void close_storage() {
    if (data_file) {
        fclose(data_file);
        data_file = NULL;
    }
}

int add_task(time_t date, uint8_t count) {
    if (!data_file) return 0;

    fseek(data_file, 0, SEEK_SET);
    TaskRecord record;
    long found_pos = -1;

    while (fread(&record, sizeof(TaskRecord), 1, data_file)) {
        if (record.date == date) {
            found_pos = ftell(data_file) - sizeof(TaskRecord);
            break;
        }
    }

    if (found_pos != -1) {
        fseek(data_file, found_pos, SEEK_SET);
        record.count += count;
        fwrite(&record, sizeof(TaskRecord), 1, data_file);
    }
    else {
        record.date = date;
        record.count = count;
        fseek(data_file, 0, SEEK_END);
        fwrite(&record, sizeof(TaskRecord), 1, data_file);
    }

    return 1;
}

int get_task_count(time_t date) {
    if (!data_file) return 0;

    fseek(data_file, 0, SEEK_SET);
    TaskRecord record;

    while (fread(&record, sizeof(TaskRecord), 1, data_file)) {
        if (record.date == date) {
            return record.count;
        }
    }
    return 0;
}

int get_month_data(int year, int month, uint8_t* day_counts) {
    if (!data_file) return 0;

    for (int i = 0; i < 32; i++) {
        day_counts[i] = 0;
    }

    fseek(data_file, 0, SEEK_SET);
    TaskRecord record;
    struct tm tm_info;

    while (fread(&record, sizeof(TaskRecord), 1, data_file)) {
        time_t rec_date = record.date;
        localtime_s(&tm_info, &rec_date);

        if (tm_info.tm_year + 1900 == year && tm_info.tm_mon + 1 == month) {
            if (tm_info.tm_mday > 0 && tm_info.tm_mday <= 31) {
                day_counts[tm_info.tm_mday - 1] = record.count;
            }
        }
    }
    return 1;
}

int get_year_data(int year, uint8_t* month_totals) {
    if (!data_file) return 0;

    for (int i = 0; i < 12; i++) {
        month_totals[i] = 0;
    }

    fseek(data_file, 0, SEEK_SET);
    TaskRecord record;
    struct tm tm_info;

    while (fread(&record, sizeof(TaskRecord), 1, data_file)) {
        time_t rec_date = record.date;
        localtime_s(&tm_info, &rec_date);

        if (tm_info.tm_year + 1900 == year) {
            if (tm_info.tm_mon >= 0 && tm_info.tm_mon < 12) {
                month_totals[tm_info.tm_mon] += record.count;
            }
        }
    }
    return 1;
}

int get_range_data(time_t start, time_t end, uint32_t* total_tasks, uint32_t* total_days) {
    if (!data_file) return 0;

    *total_tasks = 0;
    *total_days = 0;

    fseek(data_file, 0, SEEK_SET);
    TaskRecord record;

    while (fread(&record, sizeof(TaskRecord), 1, data_file)) {
        if (record.date >= start && record.date <= end) {
            *total_tasks += record.count;
            (*total_days)++;
        }
    }
    return 1;
}
