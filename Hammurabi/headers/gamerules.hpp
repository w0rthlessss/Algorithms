#pragma once

namespace GameRules
{
	namespace InitialState
	{
		static constexpr int cityArea = 1000;
		static constexpr int wheat = 2800;
		static constexpr int population = 100;
	}

	static constexpr int roundCount = 10;
	static constexpr double plagueThreshold = 0.15;
	static constexpr double starvedThreshold = 0.45;
	static constexpr int minArrived{};
	static constexpr int maxArrived = 50;

	static constexpr int minWheatHarvested = 1;
	static constexpr int maxWheatHarvested = 6;
	static constexpr int wheatPerPerson = 20;
	static constexpr int maxAcresPerPerson = 10;
	static constexpr double wheatForSeeds = 0.5;

	static constexpr int minAcrePrice = 17;
	static constexpr int maxAcrePrice = 26;

	static constexpr double maxWheatLost = 0.07;

} // namespace GameRules
