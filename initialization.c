#include "battle_system.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Initialize the types by reading from the types.txt file
void initializeTypes(Type *type)
{

    FILE *file = fopen("types.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file\n");
        exit(1);
    }

    for (int i = 0; i < TYPE_EFFECT_COUNT - 1; i++)
    {
        fscanf(file, "%s", type[i].name);

        for (int j = 0; j < TYPE_EFFECT_COUNT - 1; j++)
        {
            strcpy(type[i].effects[j].atkName, type[i].name);
            fscanf(file, "%s %lf", type[i].effects[j].defName, &type[i].effects[j].multiplier);
        }

        // Set the last effect none for each type
        strcpy(type[i].effects[TYPE_EFFECT_COUNT - 1].atkName, type[i].name);
        strcpy(type[i].effects[TYPE_EFFECT_COUNT - 1].defName, "None");
        type[i].effects[TYPE_EFFECT_COUNT - 1].multiplier = 1.0;
    }

    fclose(file);
}

Move *initializeMoves(Type *types, int *moveCount)
{
    FILE *file = fopen("moves.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file\n");
        exit(1);
    }
    // Count the number of moves in the file
    int move_count = 0;
    char line[100];
    while (fgets(line, sizeof line, file) != NULL)
    {
        move_count++;
    }

    fclose(file);
    file = fopen("moves.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file");
        exit(1);
    }

    Move *move = (Move *)malloc(move_count * sizeof(Move));
    if (move == NULL)
    {
        printf("Error allocating memory");
        exit(1);
    }

    // Read the moves from the file
    for (int i = 0; i < move_count; i++)
    {
        char category[20];
        char typeName[20];
        fscanf(file, "%s %s %s %lf", move[i].name, typeName, category, &move[i].power);

        // Set the type of the move

        for (int j = 0; j < TYPE_EFFECT_COUNT - 1; j++)
        {
            if (strcmp(typeName, types[j].name) == 0)
            {
                move[i].type = types[j];
                break;
            }
        }

        // Set the category by reading from the file
        if (strcmp(category, "Physical") == 0)
        {
            move[i].category = PHYSICAL;
            move[i].range = 2;
        }
        else if (strcmp(category, "Special") == 0)
        {
            move[i].category = SPECIAL;
            move[i].range = 4;
        }
        else
        {
            printf("Invalid category: %s\n", category);
            free(move);
            exit(1);
        }
    }

    fclose(file);
    *moveCount = move_count;
    return move;
}