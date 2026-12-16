
#include <stdio.h>
#include "project.h"
#include "DC_calculations.h"

int main(void)
{
    int choice;
    int ch;

    do
    {
        printf("\n");
        printf("============================================\n");
        printf("       SMART CAMPUS ELECTRICAL GRID\n");
        printf("       SIMULATOR AND ENERGY MANAGEMENT\n");
        printf("============================================\n");

        printf("\n1. Campus Configuration\n");
        printf("2. DC Circuit Analysis\n");
        printf("3. AC Circuit Analysis\n");
        printf("4. Transformer Monitoring\n");
        printf("5. Energy Management\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin))
                break;

            printf("Invalid input. Please enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Clear invalid input */
            }

            continue;
        }

        switch (choice)
        {
            case 1:
                runCampusMenu();
                break;

            case 2:
                runDCMenu();
                break;

            case 3:
                runACCalculations();
                break;

            case 4:
                runTransformerMenu();
                break;

            case 5:
                runEnergyMenu();
                break;

            case 0:
                printf("\nThank you for using Smart Campus Electrical Grid Simulator!\n");
                printf("Exiting program...\n");
                break;

            default:
                printf("\nInvalid choice. Please select between 0 and 5.\n");
        }

    } while (choice != 0);

    return 0;
}
