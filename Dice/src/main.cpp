#include "dice.hpp"

#include <stdio.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
    struct Experiment
    {
        const char* name;
        int diceCount;
        int sides;
    };

    const Experiment kExperiments[6] = {
        {"1d6", 1, 6}, {"2d6", 2, 6}, {"3d6", 3, 6},
        {"1d10", 1, 10}, {"2d10", 2, 10}, {"3d10", 3, 10}
    };

    int ReadTrials(int* trials)
    {
        for (;;) {
            printf("Число бросков для каждого распределения: ");
            if (scanf("%d", trials) == 1 && *trials > 0)
                return 1;
            if (feof(stdin) || ferror(stdin))
                return 0;
            int character;
            while ((character = getchar()) != '\n' && character != EOF) {
            }
            printf("Введите положительное целое число.\n");
        }
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    int trials = 0;
    if (!ReadTrials(&trials))
        return 0;

    long long frequencies[6][31] = {};
    long long largestBin = 0;

    for (int experiment = 0; experiment < 6; ++experiment) {
        const Experiment& current = kExperiments[experiment];
        const DiceGroup group = {current.diceCount, current.sides, 0};
        const DiceSpecification specification = {&group, 1};
        for (int trial = 0; trial < trials; ++trial) {
            int result = 0;
            if (DiceRoll(&specification, &result) != DICE_OK) {
                fprintf(stderr, "Ошибка при моделировании броска.\n");
                return 1;
            }
            ++frequencies[experiment][result];
        }
        const int first = current.diceCount;
        const int last = current.diceCount * current.sides;
        for (int sum = first; sum <= last; ++sum) {
            if (frequencies[experiment][sum] > largestBin)
                largestBin = frequencies[experiment][sum];
        }
    }

    const int maximumBarWidth = 40;
    printf("\nЧастоты исходов (общая шкала для всех распределений):\n");
    for (int experiment = 0; experiment < 6; ++experiment) {
        const Experiment& current = kExperiments[experiment];
        printf("\n%s:\n", current.name);
        const int first = current.diceCount;
        const int last = current.diceCount * current.sides;
        for (int sum = first; sum <= last; ++sum) {
            const long long frequency = frequencies[experiment][sum];
            const int width = (int)((frequency * maximumBarWidth + largestBin / 2) / largestBin);
            printf("  %2d | ", sum);
            if (frequency != 0 && width == 0)
                putchar('*');
            else {
                for (int column = 0; column < width; ++column)
                    putchar('%');
            }
            printf(" %lld (%.2f%%)\n", frequency, 100.0 * (double)frequency / trials);
        }
    }

    printf("\nКаждая полоса показывает частоту из %d опытов; процент — оценка вероятности.\n", trials);
    return 0;
    
}
