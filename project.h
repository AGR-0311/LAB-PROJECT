
#ifndef PROJECT_H
#define PROJECT_H

// MEMBER 1: CAMPUS CONFIGURATION
void displayBuildings(void);
void changeBuildingLoad(void);
float calculateTotalLoad(void);
// MEMBER 2: DC CIRCUIT
float calculateCurrent(float V, float R);
float seriesResistance(float R1, float R2);
float parallelResistance(float R1, float R2);
float calculatePower(float V, float I);

// MEMBER 3: AC CIRCUIT
// MEMBER 3: AC CIRCUIT
float calculateRMS(float peak);
float calculateAverage(float peak);
float singlePhasePower(float V, float I, float pf);
float threePhasePower(float V, float I, float pf);
void compareSingleAndThreePhase(float V1, float I1, float V3, float I3, float pf);
void runACCalculations(void);

// MEMBER 4: TRANSFORMER
float calculateTurnsRatio(float V1, float V2);
float calculateEfficiency(float output, float input);
float calculateLoading(float apparentPower, float ratedPower);
void runTransformerMenu(void);
// MEMBER 6: ENERGY MANAGEMENT
float calculateEnergy(float power, float hours);
void detectOverload(float actual, float rated);
void findHighestConsumption(void);
void suggestEnergySaving(void);
void runEnergyMenu(void);

void switchBuilding(void);
void runCampusMenu(void);

#endif
