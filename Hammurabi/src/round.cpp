#include "../headers/round.hpp"
#include "../headers/rng.hpp"
#include <climits>
#include <cmath>
#include <iomanip>
#include <istream>
#include <ostream>

GameRound::GameRound()
{
	acrePrice = RNG::GetRandomInt(GameRules::minAcrePrice,
		GameRules::maxAcrePrice);
}

bool GameRound::NextRound(int acresBought, int acresSold, int wheatForFood,
	int acresToSow, const char*& error)
{
	error = "";
	if (IsFinished()) {
		error = "Игра уже завершена.";
		return false;
	}
	if (acresBought < 0 || acresSold < 0 || wheatForFood < 0 || acresToSow < 0) {
		error = "Значения не могут быть отрицательными.";
		return false;
	}

	// Сначала проверяем весь план, не изменяя ресурсы города.
	double wheatAfterTrade = currentWheat - static_cast<double>(acresBought) * acrePrice;
	long long areaAfterTrade = static_cast<long long>(cityArea) + acresBought;
	if (wheatAfterTrade < 0.) {
		error = "Не хватает пшеницы для покупки земли.";
		return false;
	}
	if (acresSold > areaAfterTrade) {
		error = "Нельзя продать больше земли, чем есть у города.";
		return false;
	}
	areaAfterTrade -= acresSold;
	wheatAfterTrade += static_cast<double>(acresSold) * acrePrice;
	if (areaAfterTrade > INT_MAX) {
		error = "Слишком большая площадь города.";
		return false;
	}
	if (wheatForFood > wheatAfterTrade) {
		error = "Не хватает пшеницы для питания.";
		return false;
	}
	if (acresToSow > areaAfterTrade) {
		error = "Не хватает земли для посева.";
		return false;
	}
	if (acresToSow > static_cast<long long>(currentPopulation) * GameRules::maxAcresPerPerson) {
		error = "Не хватает жителей для обработки этой площади.";
		return false;
	}
	double seedCost = acresToSow * GameRules::wheatForSeeds;
	if (seedCost > wheatAfterTrade - wheatForFood) {
		error = "После выделения еды не хватает пшеницы на семена.";
		return false;
	}

	cityArea = static_cast<int>(areaAfterTrade);
	currentWheat = wheatAfterTrade - wheatForFood - seedCost;
	sownAcres = acresToSow;
	peopleArrived = 0;
	isPlagued = false;

	wheatPerAcre = RNG::GetRandomInt(GameRules::minWheatHarvested,
		GameRules::maxWheatHarvested);
	wheatHarvested = wheatPerAcre * sownAcres;
	currentWheat += wheatHarvested;
	wheatLost = RNG::GetRandomInt(0,
		static_cast<int>(GameRules::maxWheatLost * currentWheat));
	currentWheat -= wheatLost;

	peopleStarved = currentPopulation - wheatForFood / GameRules::wheatPerPerson;
	if (peopleStarved < 0)
		peopleStarved = 0;
	double starvedPart = static_cast<double>(peopleStarved) / currentPopulation;
	starvationPercentSum += starvedPart * 100.;
	++completedRounds;
	currentPopulation -= peopleStarved;

	if (starvedPart > GameRules::starvedThreshold || currentPopulation == 0) {
		isLost = true;
		return true;
	}

	double arrived = peopleStarved / 2 + (5 - wheatPerAcre) * currentWheat / 600. + 1;
	if (arrived < GameRules::minArrived)
		arrived = GameRules::minArrived;
	if (arrived > GameRules::maxArrived)
		arrived = GameRules::maxArrived;
	peopleArrived = static_cast<int>(arrived);
	currentPopulation += peopleArrived;

	isPlagued = RNG::GetRandomDouble(0., 1.) < GameRules::plagueThreshold;
	if (isPlagued)
		currentPopulation /= 2;
	if (currentPopulation == 0)
		isLost = true;

	if (!IsFinished()) {
		++roundNumber;
		acrePrice = RNG::GetRandomInt(GameRules::minAcrePrice,
			GameRules::maxAcrePrice);
	}
	return true;
}

bool GameRound::IsFinished() const
{
	return isLost || completedRounds == GameRules::roundCount;
}

double GameRound::GetAverageStarvation() const
{
	return completedRounds == 0 ? 0. : starvationPercentSum / completedRounds;
}

double GameRound::GetAcresPerPerson() const
{
	return currentPopulation == 0 ? 0. : static_cast<double>(cityArea) / currentPopulation;
}

const char* GameRound::GetRating() const
{
	double averageStarvation = GetAverageStarvation();
	double acresPerPerson = GetAcresPerPerson();
	if (averageStarvation > 33. && acresPerPerson < 7.)
		return "Из-за вашей некомпетентности в управлении, народ устроил бунт, и изгнал вас из города. "
			"Теперь вы вынуждены влачить жалкое существование в изгнании";
	if (averageStarvation > 10. && acresPerPerson < 9.)
		return "Вы правили железной рукой, подобно Нерону и Ивану Грозному. "
			"Народ вздохнул с облегчением, и никто больше не желает видеть вас правителем";
	if (averageStarvation > 3. && acresPerPerson < 10.)
		return "Вы справились вполне неплохо, у вас, конечно, есть недоброжелатели, "
			"но многие хотели бы увидеть вас во главе города снова";
	return "Фантастика! Карл Великий, Дизраэли и Джефферсон вместе не справились бы лучше";
}

bool GameRound::Save(std::ostream& output) const
{
	if (IsFinished())
		return false;
	output << "1001 1\n" << std::setprecision(17)
		<< roundNumber << ' ' << completedRounds << '\n'
		<< currentPopulation << ' ' << currentWheat << ' ' << cityArea << ' ' << acrePrice << '\n'
		<< peopleStarved << ' ' << peopleArrived << ' ' << isPlagued << '\n'
		<< wheatHarvested << ' ' << wheatPerAcre << ' ' << wheatLost << ' ' << sownAcres << '\n'
		<< starvationPercentSum << '\n';
	return static_cast<bool>(output);
}

bool GameRound::Load(std::istream& input)
{
	// Не заменяем текущую игру, пока весь файл не прочитан и не проверен.
	GameRound loaded = *this;
	int marker{};
	int version{};
	int plagued{};
	if (!(input >> marker >> version) || marker != 1001 || version != 1)
		return false;
	if (!(input >> loaded.roundNumber >> loaded.completedRounds
		>> loaded.currentPopulation >> loaded.currentWheat >> loaded.cityArea >> loaded.acrePrice
		>> loaded.peopleStarved >> loaded.peopleArrived >> plagued
		>> loaded.wheatHarvested >> loaded.wheatPerAcre >> loaded.wheatLost >> loaded.sownAcres
		>> loaded.starvationPercentSum))
		return false;
	input >> std::ws;
	if (!input.eof())
		return false;

	if (loaded.roundNumber < 1 || loaded.roundNumber > GameRules::roundCount
		|| loaded.completedRounds != loaded.roundNumber - 1)
		return false;
	int maxPopulation = GameRules::InitialState::population
		+ loaded.completedRounds * GameRules::maxArrived;
	if (loaded.currentPopulation <= 0 || loaded.currentPopulation > maxPopulation
		|| !std::isfinite(loaded.currentWheat) || loaded.currentWheat < 0.
		|| loaded.currentWheat > INT_MAX
		|| loaded.cityArea < 0
		|| loaded.acrePrice < GameRules::minAcrePrice || loaded.acrePrice > GameRules::maxAcrePrice
		|| loaded.peopleStarved < 0 || loaded.peopleStarved > maxPopulation
		|| loaded.peopleArrived < GameRules::minArrived || loaded.peopleArrived > GameRules::maxArrived
		|| (plagued != 0 && plagued != 1)
		|| loaded.wheatPerAcre < 0 || loaded.wheatPerAcre > GameRules::maxWheatHarvested
		|| loaded.sownAcres < 0 || loaded.sownAcres > maxPopulation * GameRules::maxAcresPerPerson
		|| loaded.wheatHarvested != loaded.sownAcres * loaded.wheatPerAcre
		|| loaded.wheatLost < 0
		|| !std::isfinite(loaded.starvationPercentSum) || loaded.starvationPercentSum < 0.
		|| loaded.starvationPercentSum > loaded.completedRounds * GameRules::starvedThreshold * 100.)
		return false;
	double maxResources = GameRules::InitialState::wheat
		+ GameRules::InitialState::cityArea * GameRules::maxAcrePrice;
	for (int year{}; year < loaded.completedRounds; ++year)
		maxResources = maxResources * GameRules::maxAcrePrice / GameRules::minAcrePrice
			+ maxPopulation * GameRules::maxAcresPerPerson * GameRules::maxWheatHarvested;
	if (loaded.currentWheat + static_cast<double>(loaded.cityArea) * GameRules::minAcrePrice > maxResources)
		return false;
	if (loaded.completedRounds == 0
		&& (loaded.currentPopulation != GameRules::InitialState::population
			|| loaded.currentWheat != GameRules::InitialState::wheat
			|| loaded.cityArea != GameRules::InitialState::cityArea
			|| loaded.peopleStarved != 0 || loaded.peopleArrived != 0 || plagued != 0
			|| loaded.wheatHarvested != 0 || loaded.wheatPerAcre != 0
			|| loaded.wheatLost != 0 || loaded.sownAcres != 0))
		return false;
	if (loaded.completedRounds > 0 && loaded.wheatPerAcre < GameRules::minWheatHarvested)
		return false;

	loaded.isPlagued = plagued != 0;
	loaded.isLost = false;
	*this = loaded;
	return true;
}
