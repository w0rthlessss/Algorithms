#pragma once

struct DiceGroup
{
    int count;
    int sides;
    int modifier;
};

struct DiceSpecification
{
    const DiceGroup* groups;
    int groupCount;
};

enum DiceStatus
{
    DICE_OK = 0,
    DICE_INVALID_ARGUMENT = 1,
    DICE_RESULT_OVERFLOW = 2
};

int DiceRoll(const DiceSpecification* specification, int* result);
