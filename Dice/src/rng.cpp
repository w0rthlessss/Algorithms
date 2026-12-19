#include "rng.hpp"

#include <random>

std::default_random_engine RNG::eng{std::random_device{}()};

int RNG::GetRandomInt(int lowerBound, int upperBound)
{
    return std::uniform_int_distribution<int>(lowerBound, upperBound)(RNG::eng);
}

double RNG::GetRandomDouble(double lowerBound, double upperBound)
{
    return std::uniform_real_distribution<double>(lowerBound, upperBound)(RNG::eng);
}

void RNG::Seed(unsigned int seed)
{
    RNG::eng.seed(seed);
}
