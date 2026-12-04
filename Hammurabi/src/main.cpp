#include "../headers/round.hpp"
#include <cerrno>
#include <climits>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace
{
	const char* saveFile = "hammurabi.save";
	const char* backupFile = "hammurabi.save.bak";
	const char* tempFile = "hammurabi.save.tmp";

	bool ReadInt(const char* prompt, int& value)
	{
		while (true) {
			std::cout << prompt;
			int number{};
			if (!(std::cin >> number)) {
				if (std::cin.eof() || std::cin.bad())
					return false;
				std::cin.clear();
				std::cin.ignore(INT_MAX, '\n');
			}
			else {
				bool valid = number >= 0;
				char symbol{};
				while (std::cin.get(symbol) && symbol != '\n') {
					if (symbol != ' ' && symbol != '\t' && symbol != '\r')
						valid = false;
				}
				if (valid) {
					value = number;
					return true;
				}
				if (std::cin.eof() || std::cin.bad())
					return false;
			}
			std::cout << "Введите целое неотрицательное число в пределах int.\n";
		}
	}

	bool ReadChoice(const char* prompt, int& choice)
	{
		while (ReadInt(prompt, choice)) {
			if (choice == 0 || choice == 1)
				return true;
			std::cout << "Выберите 0 или 1.\n";
		}
		return false;
	}

	bool FileExists(const char* path)
	{
		std::ifstream input(path);
		return input.is_open();
	}

	bool RemoveFile(const char* path)
	{
		return std::remove(path) == 0 || errno == ENOENT;
	}

	bool ClearSave()
	{
		return RemoveFile(saveFile) && RemoveFile(backupFile) && RemoveFile(tempFile);
	}

	bool SaveGame(const GameRound& game)
	{
		std::ofstream output(tempFile);
		if (!output || !game.Save(output))
			return false;
		output.close();
		if (!output)
			return false;

		if (FileExists(saveFile)) {
			if (!RemoveFile(backupFile) || std::rename(saveFile, backupFile) != 0)
				return false;
		}
		return std::rename(tempFile, saveFile) == 0;
	}

	bool LoadGame(GameRound& game)
	{
		std::ifstream input(saveFile);
		if (input && game.Load(input))
			return true;
		std::ifstream backup(backupFile);
		if (backup && game.Load(backup)) {
			std::cout << "Основное сохранение недоступно. Найдена резервная копия.\n";
			return true;
		}
		return false;
	}

	void PrintReport(const GameRound& game)
	{
		std::cout << "\n--- Отчёт о городе ---\n";
		if (!game.IsFinished())
			std::cout << "Год правления: " << game.GetRoundNumber() << '\n';
		if (game.GetPeopleStarved() != 0)
			std::cout << "Умерли от голода: " << game.GetPeopleStarved() << '\n';
		if (game.GetPeopleArrived() != 0)
			std::cout << "Прибыли жители: " << game.GetPeopleArrived() << '\n';
		if (game.IsPlagued())
			std::cout << "В городе была чума: население сократилось вдвое.\n";
		std::cout << "Население: " << game.GetPopulation()
			<< "\nСобрано пшеницы: " << game.GetWheatHarvested()
			<< ", с каждого акра: " << game.GetWheatPerAcre()
			<< "\nКрысы уничтожили: " << game.GetWheatLost()
			<< "\nПшеницы в запасе: " << std::fixed << std::setprecision(1) << game.GetWheat()
			<< "\nЗемля города: " << game.GetCityArea() << " акров\n";
		if (!game.IsFinished())
			std::cout << "Цена акра: " << game.GetAcrePrice() << " бушелей\n";
	}
}

int main()
{

	// Строки программы и кодовые страницы консоли используют UTF-8.
#ifdef _WIN32
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
#endif
	std::cout << "Город и урожай: десять лет правления\n";
	GameRound game{};
	GameRound savedGame = game;
	int choice{};
	if (LoadGame(savedGame)) {
		if (!ReadChoice("Продолжить сохранённую игру? 1 — да, 0 — новая игра: ", choice))
			return 0;
		if (choice == 1)
			game = savedGame;
		else if (!ClearSave()) {
			std::cerr << "Не удалось убрать старое сохранение. Новая игра не начата.\n";
			return 1;
		}
	}
	else if (FileExists(saveFile) || FileExists(backupFile)) {
		std::cerr << "Сохранение повреждено или недоступно.\n";
		if (!ReadChoice("Начать новую игру? 1 — да, 0 — выйти: ", choice) || choice == 0)
			return 0;
		if (!ClearSave()) {
			std::cerr << "Не удалось убрать старое сохранение.\n";
			return 1;
		}
	}

	while (!game.IsFinished()) {
		PrintReport(game);
		if (!ReadChoice("1 — управлять городом, 0 — сохранить и выйти: ", choice) || choice == 0) {
			if (!SaveGame(game)) {
				std::cerr << "Не удалось сохранить игру. Прогресс не записан.\n";
				return 1;
			}
			std::cout << "Игра сохранена в " << saveFile << ".\n";
			return 0;
		}

		int acresBought{};
		int acresSold{};
		int wheatForFood{};
		int acresToSow{};
		const char* error = "";
		do {
			if (!ReadInt("Сколько акров купить? ", acresBought)
				|| !ReadInt("Сколько акров продать? ", acresSold)
				|| !ReadInt("Сколько бушелей выделить на еду? ", wheatForFood)
				|| !ReadInt("Сколько акров засеять? ", acresToSow))
			{
				if (!SaveGame(game)) {
					std::cerr << "Ввод завершён, но сохранить игру не удалось.\n";
					return 1;
				}
				std::cout << "\nВвод завершён. Игра сохранена до текущего хода.\n";
				return 0;
			}
			if (game.NextRound(acresBought, acresSold, wheatForFood, acresToSow, error))
				break;
			std::cout << error << " Введите решения заново.\n";
		} while (true);
	}

	PrintReport(game);
	if (game.IsLost())
		std::cout << "Правление окончено: город потерял население или слишком много жителей умерли от голода.\n";
	else
		std::cout << "\nДесять лет завершены.\nСреднегодовой процент умерших от голода: "
			<< game.GetAverageStarvation() << "%\nАкров на жителя: "
			<< game.GetAcresPerPerson() << '\n' << game.GetRating() << '\n';
	if (!ClearSave()) {
		std::cerr << "Не удалось удалить старое сохранение завершённой игры.\n";
		return 1;
	}

	return 0;
}
