#include "calendar.h"
#include "storage.h"
#include <stdio.h>
#include <time.h>

int get_days_in_month(int year, int month) {
	if (month < 1 || month > 12) return 0;

	int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	if (month == 2) {
		if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
			return 29;
		}
	}
	return days_in_month[month - 1];
}

int get_first_weekday(int year, int month) {
	struct tm tm = {0};
	tm.tm_year = year - 1900;
	tm.tm_mon = month - 1;
	tm.tm_mday = 1;
	mktime(&tm);
	return tm.tm_wday;
}

void print_calendar(int year, int month, const uint8_t* day_counts)  {
	printf("\n=== Календарь %d-%02d ===\n\n", year, month);
	printf(" Пн  Вт  Ср  Чт  Пт  Сб  Вс\n");

	int days = get_days_in_month(year, month);
	int first_day = get_first_weekday(year, month);

	int weekday_offset = (first_day == 0) ? 6 : first_day - 1;

	for (int i = 0; i < weekday_offset; i++) {
		printf("   ");
	}

	for (int day = 1; day <= days; day++) {
		if (day_counts && day_counts[day - 1] > 0) {
			printf("%3d*", day);
		} else {
			printf("%3d ", day);
		}

		if ((weekday_offset + day) % 7 == 0) {
			printf("\n");
		}
	}
	printf("\n\n* - выполненные задачи\n");
}

void print_current_month_calendar() {
	time_t now = time(NULL);
	struct tm* tm_info = localtime(&now);

	int year = tm_info->tm_year + 1900;
	int month = tm_info->tm_mon + 1;

	uint8_t day_counts[32] = {0};
	get_month_data(year, month, day_counts);

	print_calendar(year, month, day_counts);
}
