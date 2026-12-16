
#include <stdio.h>
#include <math.h>
#include "DC_calculations.h"

/* Internal function declarations */
void ohmsLaw(void);
void seriesCircuit(void);
void parallelCircuit(void);
void simulateKCL(void);
void simulateKVL(void);
void equivalentResistance(void);
void analyseSources(void);
void simulateRL(void);
void simulateRC(void);
void buildingLoad(void);


/* 1. OHM'S LAW */
void ohmsLaw(void)
{
    int choice;
    double v, i, r;

    printf("\n--- OHM'S LAW ---\n");
    printf("1. Calculate Voltage\n");
    printf("2. Calculate Current\n");
    printf("3. Calculate Resistance\n");
    printf("Choose: ");

    if (scanf("%d", &choice) != 1)
        return;

    if (choice == 1)
    {
        printf("Enter current (A) and resistance (ohm): ");

        if (scanf("%lf%lf", &i, &r) != 2 || r <= 0)
        {
            printf("Invalid input.\n");
            return;
        }

        printf("Voltage = %.3f V\n", i * r);
    }
    else if (choice == 2)
    {
        printf("Enter voltage (V) and resistance (ohm): ");

        if (scanf("%lf%lf", &v, &r) != 2 || r <= 0)
        {
            printf("Invalid input.\n");
            return;
        }

        printf("Current = %.3f A\n", v / r);
    }
    else if (choice == 3)
    {
        printf("Enter voltage (V) and current (A): ");

        if (scanf("%lf%lf", &v, &i) != 2 || i == 0)
        {
            printf("Invalid input.\n");
            return;
        }

        printf("Resistance = %.3f ohm\n", v / i);
    }
    else
    {
        printf("Invalid choice.\n");
    }
}


/* 2. SERIES CIRCUIT */
void seriesCircuit(void)
{
    int n, k;
    double r, total = 0, v;

    printf("\n--- SERIES CIRCUIT ---\n");
    printf("Number of resistors (1-100): ");

    if (scanf("%d", &n) != 1 || n < 1 || n > 100)
    {
        printf("Invalid count.\n");
        return;
    }

    for (k = 1; k <= n; k++)
    {
        printf("Enter R%d (ohm): ", k);

        if (scanf("%lf", &r) != 1 || r <= 0)
        {
            printf("Invalid resistance.\n");
            return;
        }

        total += r;
    }

    printf("Supply voltage (V): ");

    if (scanf("%lf", &v) != 1 || v < 0)
    {
        printf("Invalid voltage.\n");
        return;
    }

    printf("Equivalent resistance = %.3f ohm\n", total);
    printf("Circuit current = %.3f A\n", v / total);
    printf("Total power = %.3f W\n", (v * v) / total);
}


/* 3. PARALLEL CIRCUIT */
void parallelCircuit(void)
{
    int n, k;
    double r, sum = 0, v, total;

    printf("\n--- PARALLEL CIRCUIT ---\n");
    printf("Number of resistors (1-100): ");

    if (scanf("%d", &n) != 1 || n < 1 || n > 100)
    {
        printf("Invalid count.\n");
        return;
    }

    for (k = 1; k <= n; k++)
    {
        printf("Enter R%d (ohm): ", k);

        if (scanf("%lf", &r) != 1 || r <= 0)
        {
            printf("Invalid resistance.\n");
            return;
        }

        sum += 1.0 / r;
    }

    printf("Supply voltage (V): ");

    if (scanf("%lf", &v) != 1 || v < 0)
    {
        printf("Invalid voltage.\n");
        return;
    }

    total = 1.0 / sum;

    printf("Equivalent resistance = %.3f ohm\n", total);
    printf("Total current = %.3f A\n", v / total);
    printf("Total power = %.3f W\n", (v * v) / total);
}


/* 4. KIRCHHOFF'S CURRENT LAW */
void simulateKCL(void)
{
    int n, k;
    double current, incoming = 0, outgoing = 0;

    printf("\n--- KIRCHHOFF'S CURRENT LAW ---\n");
    printf("Sum of entering currents = sum of leaving currents.\n");

    printf("Number of known entering branches (0-100): ");

    if (scanf("%d", &n) != 1 || n < 0 || n > 100)
    {
        printf("Invalid count.\n");
        return;
    }

    for (k = 1; k <= n; k++)
    {
        printf("Entering current %d (A): ", k);

        if (scanf("%lf", &current) != 1 || current < 0)
        {
            printf("Invalid current.\n");
            return;
        }

        incoming += current;
    }

    printf("Number of known leaving branches (0-100): ");

    if (scanf("%d", &n) != 1 || n < 0 || n > 100)
    {
        printf("Invalid count.\n");
        return;
    }

    for (k = 1; k <= n; k++)
    {
        printf("Leaving current %d (A): ", k);

        if (scanf("%lf", &current) != 1 || current < 0)
        {
            printf("Invalid current.\n");
            return;
        }

        outgoing += current;
    }

    current = incoming - outgoing;

    printf("Total entering current = %.3f A\n", incoming);
    printf("Total leaving current = %.3f A\n", outgoing);

    if (current >= 0)
        printf("Unknown branch current = %.3f A leaving the node\n", current);
    else
        printf("Unknown branch current = %.3f A entering the node\n", -current);
}


/* 5. KIRCHHOFF'S VOLTAGE LAW */
void simulateKVL(void)
{
    int n, k;
    double supply, drop, total = 0;

    printf("\n--- KIRCHHOFF'S VOLTAGE LAW ---\n");
    printf("Voltage rises = voltage drops in a closed loop.\n");

    printf("Number of known voltage drops (0-100): ");

    if (scanf("%d", &n) != 1 || n < 0 || n > 100)
    {
        printf("Invalid count.\n");
        return;
    }

    for (k = 1; k <= n; k++)
    {
        printf("Voltage drop %d (V): ", k);

        if (scanf("%lf", &drop) != 1 || drop < 0)
        {
            printf("Invalid voltage drop.\n");
            return;
        }

        total += drop;
    }

    printf("Supply voltage rise (V): ");

    if (scanf("%lf", &supply) != 1 || supply < 0)
    {
        printf("Invalid supply voltage.\n");
        return;
    }

    printf("Total known voltage drops = %.3f V\n", total);
    printf("Remaining signed voltage drop = %.3f V\n", supply - total);

    if (supply < total)
        printf("The negative result indicates an assumed voltage rise.\n");
}


/* 6. EQUIVALENT RESISTANCE */
void equivalentResistance(void)
{
    int type, n, k;
    double r, sum = 0;

    printf("\n--- EQUIVALENT RESISTANCE ---\n");
    printf("1. Series combination\n");
    printf("2. Parallel combination\n");
    printf("Choose: ");

    if (scanf("%d", &type) != 1 || (type != 1 && type != 2))
    {
        printf("Invalid choice.\n");
        return;
    }

    printf("Number of resistors (1-100): ");

    if (scanf("%d", &n) != 1 || n < 1 || n > 100)
    {
        printf("Invalid count.\n");
        return;
    }

    for (k = 1; k <= n; k++)
    {
        printf("Enter R%d (ohm): ", k);

        if (scanf("%lf", &r) != 1 || r <= 0)
        {
            printf("Invalid resistance.\n");
            return;
        }

        if (type == 1)
            sum += r;
        else
            sum += 1.0 / r;
    }

    if (type == 1)
        printf("Series equivalent resistance = %.3f ohm\n", sum);
    else
        printf("Parallel equivalent resistance = %.3f ohm\n", 1.0 / sum);
}


/* 7. ELECTRICAL SOURCE ANALYSIS */
void analyseSources(void)
{
    int choice;
    double source, r;

    printf("\n--- ELECTRICAL SOURCE ANALYSIS ---\n");
    printf("1. Voltage source\n");
    printf("2. Current source\n");
    printf("Choose: ");

    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2))
    {
        printf("Invalid choice.\n");
        return;
    }

    printf("Load resistance (ohm): ");

    if (scanf("%lf", &r) != 1 || r <= 0)
    {
        printf("Invalid resistance.\n");
        return;
    }

    if (choice == 1)
    {
        printf("Source voltage (V): ");

        if (scanf("%lf", &source) != 1 || source < 0)
        {
            printf("Invalid voltage.\n");
            return;
        }

        printf("Load current = %.3f A\n", source / r);
        printf("Load power = %.3f W\n", (source * source) / r);
    }
    else
    {
        printf("Source current (A): ");

        if (scanf("%lf", &source) != 1 || source < 0)
        {
            printf("Invalid current.\n");
            return;
        }

        printf("Load voltage = %.3f V\n", source * r);
        printf("Load power = %.3f W\n", source * source * r);
    }
}


/* 8. RL CIRCUIT STEP RESPONSE */
void simulateRL(void)
{
    double v, r, l, tau, t, current;
    int k;

    printf("\n--- RL CIRCUIT STEP RESPONSE ---\n");
    printf("Enter DC voltage (V), resistance (ohm), inductance (H): ");

    if (scanf("%lf%lf%lf", &v, &r, &l) != 3 ||
        v < 0 || r <= 0 || l <= 0)
    {
        printf("Invalid values.\n");
        return;
    }

    tau = l / r;

    printf("Time constant = %.6f s\n", tau);
    printf("Time (s)\tCurrent (A)\n");

    for (k = 0; k <= 10; k++)
    {
        t = k * tau / 2.0;
        current = (v / r) * (1.0 - exp(-t / tau));

        printf("%.6f\t%.6f\n", t, current);
    }
}


/* 9. RC CIRCUIT CHARGING RESPONSE */
void simulateRC(void)
{
    double v, r, c, tau, t, capacitorVoltage, current;
    int k;

    printf("\n--- RC CIRCUIT CHARGING RESPONSE ---\n");
    printf("Enter DC voltage (V), resistance (ohm), capacitance (F): ");

    if (scanf("%lf%lf%lf", &v, &r, &c) != 3 ||
        v < 0 || r <= 0 || c <= 0)
    {
        printf("Invalid values.\n");
        return;
    }

    tau = r * c;

    printf("Time constant = %.6f s\n", tau);
    printf("Time (s)\tCapacitor voltage (V)\tCurrent (A)\n");

    for (k = 0; k <= 10; k++)
    {
        t = k * tau / 2.0;

        capacitorVoltage = v * (1.0 - exp(-t / tau));
        current = (v / r) * exp(-t / tau);

        printf("%.6f\t%.6f\t\t%.6f\n",
               t, capacitorVoltage, current);
    }
}


/* 10. BUILDING LOAD AND ENERGY CALCULATION */
void buildingLoad(void)
{
    double power, voltage, hours, rate, current, energy;

    printf("\n--- BUILDING LOAD AND ENERGY ---\n");

    printf("Enter load power (W) and supply voltage (V): ");

    if (scanf("%lf%lf", &power, &voltage) != 2 ||
        power < 0 || voltage <= 0)
    {
        printf("Invalid load or voltage.\n");
        return;
    }

    printf("Enter operating hours and electricity rate (Rs/kWh): ");

    if (scanf("%lf%lf", &hours, &rate) != 2 ||
        hours < 0 || rate < 0)
    {
        printf("Invalid hours or rate.\n");
        return;
    }

    current = loadCurrent(power, voltage);
    energy = (power * hours) / 1000.0;

    printf("Current = %.3f A\n", current);

    if (power > 0)
        printf("Equivalent resistive load = %.3f ohm\n",
               (voltage * voltage) / power);
    else
        printf("Equivalent resistive load = infinite (no load)\n");

    printf("Energy consumption = %.3f kWh\n", energy);
    printf("Estimated electricity cost = Rs %.2f\n", energy * rate);
}


/* DC MODULE MENU */
void runDCMenu(void)
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf("       DC CIRCUIT ANALYSIS\n");
        printf("====================================\n");

        printf("1. Ohm's Law\n");
        printf("2. Series Circuit\n");
        printf("3. Parallel Circuit\n");
        printf("4. Kirchhoff's Current Law (KCL)\n");
        printf("5. Kirchhoff's Voltage Law (KVL)\n");
        printf("6. Equivalent Resistance\n");
        printf("7. Electrical Source Analysis\n");
        printf("8. RL Step Response\n");
        printf("9. RC Charging Response\n");
        printf("10. Building Load and Energy\n");
        printf("0. Back to Main Menu\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Returning to main menu.\n");
            return;
        }

        switch (choice)
        {
            case 1:
                ohmsLaw();
                break;

            case 2:
                seriesCircuit();
                break;

            case 3:
                parallelCircuit();
                break;

            case 4:
                simulateKCL();
                break;

            case 5:
                simulateKVL();
                break;

            case 6:
                equivalentResistance();
                break;

            case 7:
                analyseSources();
                break;

            case 8:
                simulateRL();
                break;

            case 9:
                simulateRC();
                break;

            case 10:
                buildingLoad();
                break;

            case 0:
                printf("Returning to Main Menu...\n");
                break;

            default:
                printf("Invalid choice. Select 0 to 10.\n");
        }

    } while (choice != 0);
}


/* HELPER FUNCTION: LOAD CURRENT */
double loadCurrent(double power, double voltage)
{
    if (voltage <= 0)
        return 0;

    return power / voltage;
}
