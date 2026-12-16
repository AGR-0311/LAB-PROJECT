
#include <stdio.h>
#include "project.h"

// Calculate Transformer Turns Ratio
float calculateTurnsRatio(float V1, float V2)
{
    if(V2 == 0)
    {
        printf("Error: Secondary voltage cannot be zero.\n");
        return 0;
    }

    return V1 / V2;
}

// Calculate Transformer Efficiency
float calculateEfficiency(float output, float input)
{
    if(input == 0)
    {
        printf("Error: Input power cannot be zero.\n");
        return 0;
    }

    return (output / input) * 100;
}

// Calculate Transformer Percentage Loading
float calculateLoading(float apparentPower, float ratedPower)
{
    if(ratedPower == 0)
    {
        printf("Error: Rated power cannot be zero.\n");
        return 0;
    }

    return (apparentPower / ratedPower) * 100;
}

// Transformer Monitoring Menu
void runTransformerMenu(void)
{
    int choice;

    float V1, V2;
    float input, output;
    float apparentPower, ratedPower;

    do
    {
        printf("\n===== TRANSFORMER MONITORING =====\n");
        printf("1. Calculate Turns Ratio\n");
        printf("2. Calculate Efficiency\n");
        printf("3. Calculate Percentage Loading\n");
        printf("4. Calculate Transformer Losses\n");
        printf("0. Back to Main Menu\n");

        printf("Enter your choice: ");

        if(scanf("%d", &choice) != 1)
            return;

        switch(choice)
        {
            case 1:
                printf("Enter primary voltage: ");
                scanf("%f", &V1);

                printf("Enter secondary voltage: ");
                scanf("%f", &V2);

                if(V2 != 0)
                {
                    printf("Turns Ratio = %.2f\n",
                           calculateTurnsRatio(V1, V2));
                }
                else
                {
                    calculateTurnsRatio(V1, V2);
                }

                break;

            case 2:
                printf("Enter input power: ");
                scanf("%f", &input);

                printf("Enter output power: ");
                scanf("%f", &output);

                if(input > 0 && output >= 0)
                {
                    printf("Efficiency = %.2f%%\n",
                           calculateEfficiency(output, input));
                }
                else
                {
                    printf("Invalid input or output power.\n");
                }

                break;

            case 3:
                printf("Enter apparent power: ");
                scanf("%f", &apparentPower);

                printf("Enter rated power: ");
                scanf("%f", &ratedPower);

                if(ratedPower > 0 && apparentPower >= 0)
                {
                    printf("Percentage Loading = %.2f%%\n",
                           calculateLoading(apparentPower, ratedPower));
                }
                else
                {
                    printf("Invalid power value.\n");
                }

                break;

            case 4:
                printf("Enter input power: ");
                scanf("%f", &input);

                printf("Enter output power: ");
                scanf("%f", &output);

                if(input > 0 && output >= 0 && output <= input)
                {
                    printf("Total Transformer Losses = %.2f W\n",
                           input - output);
                }
                else
                {
                    printf("Invalid input or output power.\n");
                }

                break;

            case 0:
                printf("Returning to Main Menu...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 0);
}
