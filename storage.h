#ifndef STORAGE_H
#define STORAGE_H

#include <time.h>
#include <stdint.h>

#pragma pack(push, 1)
typedef struct {
	time_t date;
	uint8_t count; 
} TaskRecord;
#pragma pack(pop)

int init_storage(const char* filename);
void close_storage();
int add_task(time_t date, uint8_t count);
int get_task_count(time_t date);
int get_month_data(int year, int month, uint8_t* day_counts);
int get_year_data(int year, uint8_t* month_totals);
int get_range_data(time_t start, time_t end, uint32_t* total_tasks, uint32_t* total_days);

#endif
