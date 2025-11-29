#include <stdio.h>

int gravAssistListContains(const int *list, int size, int value) 
{
	int i;
    for (i = 0; i < size; ++i) if (list[i] == value) return 1;
    return 0;
}

int calculateFuel(int fuel, int consumption, int recharge, int solarBonus,int planet, int totalPlanets, const int *gravAssists, int gravCount) 
{
    if (fuel <= 0) 
	{
        printf("Planet %d: Fuel Exhausted. Mission failed.\n", planet);
        return 0;
    }
    if (planet > totalPlanets) 
	{
        printf("All %d planets visited. Final fuel = %d\n", totalPlanets, fuel);
        return 1; 
    }

    
    fuel -= consumption;
    printf("Planet %d: After consumption (-%d) -> %d", planet, consumption, (fuel > 0 ? fuel : 0));


    if (gravAssistListContains(gravAssists, gravCount, planet)) 
	{
        fuel += recharge;
        printf(" (+gravAssist %d) -> %d", recharge, fuel);
    }

   
    if ((planet % 4) == 0)
	 {
        fuel += solarBonus;
        printf(" (+solarBonus %d) -> %d", solarBonus, fuel);
    }

    printf("\n");

    if (fuel <= 0)
	 {
        printf("Planet %d: Fuel exhausted after adjustments -> Mission failed.\n", planet);
        return 0;
    }

    return calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets, gravAssists, gravCount);
}

int main(void)
 {
    int initialFuel = 1000;
    int consumption = 150;
    int recharge = 80;     
    int solarBonus = 120; 
    int totalPlanets = 8;
    int gravAssists[] = {2, 5, 7};
    int gravCount = sizeof(gravAssists)/sizeof(gravAssists[0]);

    printf("Starting fuel: %d\n", initialFuel);
    int success = calculateFuel(initialFuel, consumption, recharge, solarBonus, 1, totalPlanets, gravAssists, gravCount);
    
	if (success) printf("Mission completed successfully.\n");
    else printf("Mission failed due to fuel exhaustion.\n");

    return 0;
}

