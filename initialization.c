#include "battle_system.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void initializeTypes(Type *type)
{

    FILE *file = fopen("types.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file\n");
        exit(1);
    }

    for (size_t i = 0; i < TYPE_EFFECT_COUNT-1; i++)
    {
        fscanf(file, "%s", type[i].name);

        for (size_t j = 0; j < TYPE_EFFECT_COUNT-1; j++)
        {
            strcpy(type[i].effects[j].atkName, type[i].name);
            fscanf(file, "%s %lf", type[i].effects[j].defName, &type[i].effects[j].multiplier);
        }
    
    strcpy (type[i].effects[TYPE_EFFECT_COUNT-1].atkName, type[i].name);
    strcpy (type[i].effects[TYPE_EFFECT_COUNT-1].defName, "None");
    type[i].effects[TYPE_EFFECT_COUNT-1].multiplier = 1.0;
    }

    fclose(file);
}