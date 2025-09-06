#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include "storage.h"
#include "calendar.h"
#include "stats.h"

void print_menu() {
	printf("\n=== Трекер ===\n");
	printf("1. Добавить задачу\n");
	printf("2. Показать календарь текущего месяца\n");
	printf("3. Показать календарь выбранного месяца\n");
	printf("4. Статистика за сегодня\n");
	printf("5. Статистика за неделю\n");
	printf("6. Статистика за месяц\n");
	printf("7. Статистика за год\n");
	printf("8. Выход\n");
	printf("Выбор: ");
	fflush(stdout);
}

void add_task_interactive() {
	time_t now = time(NULL);
	struct tm* tm_info = localtime(&now);

	printf("Дата: %02d.%02d.%d\n", tm_info->tm_mday, tm_info->tm_mon + 1, tm_info->tm_year + 1900);

	int count;
	printf("Количество выполненных задач: ");
	scanf("%d", &count);

	if (add_task(now, count)) {
		printf("Добавлено %d задач\n", count);
	} else {
		printf("Ошибка добавления\n");
	}
}

void show_custom_calendar() {
	int year, month;
	printf("Год: ");
	scanf("%d", &year);
	printf("Месяц (1-12): ");
	scanf("%d", &month);

	if (month < 1 || month > 12) {
		printf("Такого месяца не существует\n");
		return;
	}

	uint8_t day_counts[32] = {0};
	get_month_data(year, month, day_counts);
	print_calendar(year, month, day_counts);
}

int main() {
	SetConsoleOutputCP(CP_UTF8);
	if (!init_storage("tasks.dat")) {
		printf("Ошибка инициализации хранилища!\n");
		return 1;
	}

	int choice;
	char input_buffer[100];

	do{
		print_menu();

		if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL) {
			continue;
		}

		if (sscanf(input_buffer, "%d", &choice) != 1) {
			printf("Ошибка! Введите число от 1 до 8.\n");
			continue;
		}


		switch (choice) {
			case 1:
				add_task_interactive();
				break;
			case 2:
				print_current_month_calendar();
				break;
			case 3:
				show_custom_calendar();
				break;
			case 4:
				show_daily_stats();
				break;
			case 5:
				show_weekly_stats();
				break;
			case 6:
				show_monthly_stats();
				break;
			case 7:
				show_yearly_stats();
				break;
			case 8:
				printf("Спасибо за участие в бета-тестировании <3\nНажмите любую клавишу для выхода...\n");
				getchar();
				getchar();
				break;
			default:
				printf("У нас пока нет подобной функции\n");
		}
	}while (choice != 8);

	close_storage();
	return 0;
}
