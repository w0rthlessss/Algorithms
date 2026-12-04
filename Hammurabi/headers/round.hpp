#pragma once

#include "gamerules.hpp"
#include <iosfwd>

class GameRound
{
private:
	int roundNumber = 1;
	int completedRounds{};
	int peopleStarved{};
	int peopleArrived{};

	bool isPlagued{};
	bool isLost{};

	int currentPopulation = GameRules::InitialState::population;
	double currentWheat = GameRules::InitialState::wheat;

	int wheatHarvested{};
	int wheatPerAcre{};
	int wheatLost{};
	int sownAcres{};

	int cityArea = GameRules::InitialState::cityArea;
	int acrePrice{};
	double starvationPercentSum{};

public:
	GameRound();

	bool NextRound(int acresBought, int acresSold, int wheatForFood,
		int acresToSow, const char*& error);

	bool Save(std::ostream& output) const;
	bool Load(std::istream& input);

	int GetRoundNumber() const { return roundNumber; }
	int GetPopulation() const { return currentPopulation; }
	double GetWheat() const { return currentWheat; }
	int GetCityArea() const { return cityArea; }
	int GetAcrePrice() const { return acrePrice; }
	int GetPeopleStarved() const { return peopleStarved; }
	int GetPeopleArrived() const { return peopleArrived; }
	int GetWheatHarvested() const { return wheatHarvested; }
	int GetWheatPerAcre() const { return wheatPerAcre; }
	int GetWheatLost() const { return wheatLost; }
	bool IsPlagued() const { return isPlagued; }
	bool IsLost() const { return isLost; }
	bool IsFinished() const;

	double GetAverageStarvation() const;
	double GetAcresPerPerson() const;
	const char* GetRating() const;
};
