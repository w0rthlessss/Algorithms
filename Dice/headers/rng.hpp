#pragma once

#include <random>

class RNG
{
private:
    static std::default_random_engine eng;

public:
    static int GetRandomInt(int lowerBound, int upperBound);
    static double GetRandomDouble(double lowerBound, double upperBound);

    static void Seed(unsigned int seed);
};
