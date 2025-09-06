#ifndef CALENDAR_H
#define CALENDAR_H

#include <time.h>
#include <stdint.h>

void print_calendar(int year, int month, const uint8_t* day_counts);
void print_current_month_calendar();
int get_days_in_month(int year, int month);
int get_first_weekday(int year, int month);

#endif
