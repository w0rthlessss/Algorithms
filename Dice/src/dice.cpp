#include "dice.hpp"
#include "rng.hpp"

#include <limits.h>

int DiceRoll(const DiceSpecification* specification, int* result)
{
    if (specification == 0 || result == 0 ||
        specification->groupCount < 0 ||
        (specification->groupCount > 0 && specification->groups == 0))
        return DICE_INVALID_ARGUMENT;

    long long minimum = 0;
    long long maximum = 0;
    for (int i = 0; i < specification->groupCount; ++i) {
        const DiceGroup& group = specification->groups[i];
        if (group.count <= 0 || group.sides <= 0)
            return DICE_INVALID_ARGUMENT;

        const long long groupMinimum = (long long)group.count + group.modifier;
        const long long groupMaximum = (long long)group.count * group.sides + group.modifier;
        if (groupMinimum < INT_MIN || groupMinimum > INT_MAX ||
            groupMaximum < INT_MIN || groupMaximum > INT_MAX ||
            (groupMinimum > 0 && minimum > INT_MAX - groupMinimum) ||
            (groupMinimum < 0 && minimum < INT_MIN - groupMinimum) ||
            (groupMaximum > 0 && maximum > INT_MAX - groupMaximum) ||
            (groupMaximum < 0 && maximum < INT_MIN - groupMaximum))
            return DICE_RESULT_OVERFLOW;
        minimum += groupMinimum;
        maximum += groupMaximum;
    }

    long long total = 0;
    for (int i = 0; i < specification->groupCount; ++i) {
        const DiceGroup& group = specification->groups[i];
        for (int die = 0; die < group.count; ++die)
            total += RNG::GetRandomInt(1, group.sides);
        total += group.modifier;
    }

    *result = (int)total;
    return DICE_OK;
}
