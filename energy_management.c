
#include "project.h"
#include <stdio.h>

// Access variables defined in Load_calculation.c
extern char building[5][30];
extern float load[5];
extern int status[5];

// Rated capacity of each building (kW)
float ratedLoad[5] = {40, 15, 15, 20, 10};

// Calculate Energy Consumption
float calculateEnergy(float power, float hours)
{
    return power * hours;
}

// Detect Overload
void detectOverload(float actual, float rated)
{
    float excess;

    if(actual > rated)
    {
        excess = actual - rated;

        printf("\n!!! OVERLOAD WARNING !!!\n");
        printf("Actual Load: %.2f kW\n", actual);
        printf("Rated Capacity: %.2f kW\n", rated);
        printf("Excess Load: %.2f kW\n", excess);
    }
    else if(actual == rated)
    {
        printf("\nSystem Operating at Full Capacity.\n");
        printf("Actual Load: %.2f kW\n", actual);
        printf("Rated Capacity: %.2f kW\n", rated);
    }
    else
    {
        printf("\nSystem Operating Normally.\n");
        printf("Actual Load: %.2f kW\n", actual);
        printf("Rated Capacity: %.2f kW\n", rated);
    }
}

// Find Building with Highest Active Load
void findHighestConsumption(void)
{
    float maxLoad = 0;
    int maxIndex = -1;
    int i;

    for(i = 0; i < 5; i++)
    {
        if(status[i] == 1)
        {
            if(maxIndex == -1 || load[i] > maxLoad)
            {
                maxLoad = load[i];
                maxIndex = i;
            }
        }
    }

    printf("\n===== HIGHEST LOAD ANALYSIS =====\n");

    if(maxIndex == -1)
    {
        printf("No buildings are currently ON.\n");
        return;
    }

    printf("Building: %s\n", building[maxIndex]);
    printf("Highest Active Load: %.2f kW\n", maxLoad);
}

// Suggest Energy Saving Measures
void suggestEnergySaving(void)
{
    int i;
    int overloadCount = 0;

    printf("\n========================================\n");
    printf("     SMART ENERGY MANAGEMENT SYSTEM\n");
    printf("========================================\n");

    for(i = 0; i < 5; i++)
    {
        printf("\nBuilding: %s\n", building[i]);

        if(status[i] == 0)
        {
            printf("STATUS: BUILDING OFF\n");
            printf("Active Load: 0.00 kW\n");
            continue;
        }

        if(load[i] > ratedLoad[i])
        {
            overloadCount++;

            printf("STATUS: OVERLOAD DETECTED!\n");

            switch(i)
            {
                case 0:
                    printf("Suggestion: Check unnecessary simultaneous use of lights, fans and AC.\n");
                    break;

                case 1:
                    printf("Suggestion: Shut down idle computers and unused equipment.\n");
                    break;

                case 2:
                    printf("Suggestion: Switch off unused experimental equipment.\n");
                    break;

                case 3:
                    printf("Suggestion: Monitor high-power appliances and avoid unnecessary simultaneous usage.\n");
                    break;

                case 4:
                    printf("Suggestion: Use occupancy-based lighting and efficient cooling.\n");
                    break;
            }

            printf("Actual Load: %.2f kW\n", load[i]);
            printf("Rated Capacity: %.2f kW\n", ratedLoad[i]);
            printf("Excess Load: %.2f kW\n",
                   load[i] - ratedLoad[i]);
        }
        else if(load[i] == ratedLoad[i])
        {
            printf("STATUS: OPERATING AT RATED CAPACITY\n");
            printf("Actual Load: %.2f kW\n", load[i]);
            printf("Avoid increasing additional electrical load.\n");
        }
        else
        {
            printf("STATUS: NORMAL OPERATION\n");
            printf("Actual Load: %.2f kW\n", load[i]);
            printf("No overload detected.\n");
        }
    }

    printf("\n========================================\n");
    printf("       CAMPUS ENERGY SUMMARY\n");
    printf("========================================\n");

    printf("Buildings with overload: %d\n", overloadCount);

    if(overloadCount == 0)
        printf("All active buildings are within rated capacity.\n");
    else
        printf("Attention required in %d building(s).\n", overloadCount);

    printf("========================================\n");
}

// Energy Management Menu
void runEnergyMenu(void)
{
    int choice;
    int buildingChoice;

    float power, hours, energy;

    do
    {
        printf("\n===== ENERGY MANAGEMENT =====\n");
        printf("1. Calculate Energy Consumption\n");
        printf("2. Detect Building Overload\n");
        printf("3. Find Highest Consumption\n");
        printf("4. Suggest Energy Saving Measures\n");
        printf("0. Back to Main Menu\n");

        printf("Enter your choice: ");

        if(scanf("%d", &choice) != 1)
            return;

        switch(choice)
        {
            case 1:
                printf("Enter power in kW: ");
                scanf("%f", &power);

                printf("Enter operating hours: ");
                scanf("%f", &hours);

                if(power >= 0 && hours >= 0)
                {
                    energy = calculateEnergy(power, hours);

                    printf("Energy Consumption = %.2f kWh\n", energy);
                }
                else
                {
                    printf("Invalid power or operating hours.\n");
                }

                break;

            case 2:
                printf("\nSelect Building:\n");

                for(int i = 0; i < 5; i++)
                {
                    printf("%d. %s\n", i + 1, building[i]);
                }

                printf("Enter building number: ");
                scanf("%d", &buildingChoice);

                if(buildingChoice >= 1 && buildingChoice <= 5)
                {
                    int index = buildingChoice - 1;

                    if(status[index] == 0)
                    {
                        printf("%s is currently OFF.\n", building[index]);
                    }
                    else
                    {
                        printf("\nBuilding: %s\n", building[index]);

                        detectOverload(load[index], ratedLoad[index]);
                    }
                }
                else
                {
                    printf("Invalid building number.\n");
                }

                break;

            case 3:
                findHighestConsumption();
                break;

            case 4:
                suggestEnergySaving();
                break;

            case 0:
                printf("Returning to Main Menu...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 0);
}
