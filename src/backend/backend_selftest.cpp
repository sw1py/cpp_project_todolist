#include "storage.h"  // Данные и функции бэкенда
#include "Overdue_deadline.h"
#ifdef NDEBUG
#undef NDEBUG // В тесте проверки должны работать и в Release-сборке.
#endif
#include <cassert>     // Проверки assert
#include <chrono>      // Время для имени временной папки
#include <cmath>       // std::abs для сравнения дробных чисел
#include <filesystem>  // Создание и удаление временной папки
#include <fstream>     // Запись тестового JSON-файла
#include <iostream>    // Вывод сообщения в терминал

int main()
{
	// Создаём отдельную папку, чтобы не затронуть данные приложения.
	auto directory = std::filesystem::temp_directory_path() /
		("todolist-test-" + std::to_string(
			std::chrono::steady_clock::now().time_since_epoch().count()));
	bool directory_created = std::filesystem::create_directory(directory);
	assert(directory_created);
	if (!directory_created)
		return 1;

	std::string valid_file = (directory / "valid.json").string();
	std::string bad_file = (directory / "bad.json").string();

	AppData data;
	const std::string day = "09.12.2026";
	Deadline now{day, "12:00"};

	// Создаём четыре задачи с разными результатами.
	for (int i = 0; i < 4; ++i)
		assert(add_task(data.tasks, data.next_id, "Задача", "", day));

	assert(data.tasks[0].set_deadline(day, "10:00"));
	assert(data.tasks[1].set_deadline(day, "10:00"));
	assert(data.tasks[2].set_deadline(day, "10:00"));
	assert(data.tasks[3].set_deadline(day, "15:00"));

	assert(data.tasks[0].mark_done({day, "10:00"}));
	assert(data.tasks[1].mark_done({day, "11:00"}));
	assert(!data.tasks[1].mark_done({"ошибка", "11:00"}));
	assert(is_overdue(data.tasks[2], now));

	// Проверяем статистику и процент пропущенных сроков.
	TaskStats stats = compute_task_stats(data.tasks, now);
	assert(stats.done_on_time == 1);
	assert(stats.done_late == 1);
	assert(stats.overdue_open == 1);
	assert(stats.pending == 1);
	assert(std::abs(stats.missed_percent() - 66.6666667) < 0.01);
	assert(compute_task_stats({}, now).missed_percent() == 0);

	data.tasks[0].mark_undone();
	assert(data.tasks[0].get_completed().date.empty());
	assert(data.tasks[0].mark_done({day, "10:00"}));

	// Проверяем категории и выбор важных задач.
	assert(data.add_category("Своя"));
	assert(!data.add_category("Своя"));
	assert(!data.add_category("Работа"));
	assert(data.set_record_category(1, "Своя"));
	assert(data.rename_category("Своя", "Другая"));
	assert(data.tasks[0].get_category() == "Другая");

	data.tasks[3].set_important(true);
	assert(upcoming_tasks(data.tasks, 5, now, true).size() == 1);

	// Сохраняем данные и читаем их заново.
	assert(data.save(valid_file));
	AppData loaded;
	assert(loaded.load(valid_file));
	assert(loaded.tasks.size() == 4);
	assert(loaded.tasks[0].get_completed().time == "10:00");
	assert(loaded.tasks[0].get_category() == "Другая");
	assert(loaded.tasks[3].is_important());

	assert(loaded.remove_category("Другая"));
	assert(loaded.tasks[0].get_category().empty());

	// Битый файл не должен менять загруженные данные.
	std::ofstream(bad_file) << "{\"next_id\":1}";
	assert(!loaded.load(bad_file));
	assert(loaded.tasks.size() == 4);

	// Проверяем просроченные задачи и сохранение изменений.
	AppData overdue_data;
	for (int i = 0; i < 5; ++i)
		assert(add_task(overdue_data.tasks, overdue_data.next_id, "Задача", "", "01.01.2000"));
	assert(overdue_data.tasks[0].set_deadline("02.01.2000", "10:00"));
	assert(overdue_data.tasks[1].set_deadline("01.01.2000", "10:00"));
	assert(overdue_data.tasks[2].set_deadline("01.01.9999", "10:00"));
	assert(overdue_data.tasks[3].set_deadline("01.01.2000", "10:00"));
	assert(overdue_data.tasks[3].mark_done({"01.01.2000", "11:00"}));
	auto overdue = get_overdue(overdue_data);
	assert(overdue.size() == 2);
	assert(overdue[0].get_id() == 2 && overdue[1].get_id() == 1);

	const std::string missing_file = (directory / "missing" / "data.json").string();
	assert(!complete_overdue(overdue_data, 1, missing_file));
	assert(!overdue_data.tasks[0].is_done());
	assert(!reschedule_overdue(overdue_data, 1, "01.01.9999", "12:00", missing_file));
	assert(overdue_data.tasks[0].get_deadline().date == "02.01.2000");
	assert(!reschedule_overdue(overdue_data, 1, "ошибка", "12:00", valid_file));
	assert(!complete_overdue(overdue_data, 3, valid_file));
	assert(!complete_overdue(overdue_data, 4, valid_file));
	assert(!complete_overdue(overdue_data, 0, valid_file));
	assert(!complete_overdue(overdue_data, 99, valid_file));
	assert(!complete_overdue(overdue_data, 1, ""));

	assert(complete_overdue(overdue_data, 1, valid_file));
	assert(overdue_data.tasks[0].is_done());
	AppData reloaded;
	assert(reloaded.load(valid_file));
	assert(reloaded.tasks[0].is_done());
	assert(is_valid_deadline(reloaded.tasks[0].get_completed()));
	assert(reschedule_overdue(overdue_data, 2, "01.01.9999", "12:00", valid_file));
	assert(reloaded.load(valid_file));
	assert(reloaded.tasks[1].get_deadline().date == "01.01.9999");
	assert(get_overdue(overdue_data).empty());
	assert(!reschedule_overdue(overdue_data, 2, "", "", valid_file));
	assert(overdue_data.tasks[4].set_deadline("01.01.2000", "10:00"));
	assert(reschedule_overdue(overdue_data, 5, "", "", valid_file));
	assert(overdue_data.tasks[4].get_deadline().date.empty());

	std::filesystem::remove(bad_file);
	std::filesystem::remove(valid_file);
	std::filesystem::remove(directory);
	std::cout << "Проверки пройдены\n";
}
