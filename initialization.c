#include "battle_system.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

Pokemon *initializePokemons(Type *types, Move *moves, int *pokemonCount, int *moveCount)
{
    FILE *file = fopen("pokemon.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file\n");
        freeMemory(moves, NULL);
        exit(1);
    }

    // Count the number of pokemons in the file
    int pokemon_count = 0;
    char line[100];
    while (fgets(line, sizeof line, file) != NULL)
    {
        pokemon_count++;
    }

    fclose(file);
    file = fopen("pokemon.txt", "r");

    if (file == NULL)
    {
        printf("Error opening file");
        freeMemory(moves, NULL);
        exit(1);
    }

    Pokemon *pokemon = (Pokemon *)malloc(pokemon_count * sizeof(Pokemon));
    if (pokemon == NULL)
    {
        printf("Error allocating memory");
        freeMemory(moves, pokemon);
        exit(1);
    }

    // Read the pokemons from the file
    for (int i = 0; i < pokemon_count; i++)
    {

        char typeName1[20];
        char typeName2[20];
        fscanf(file, "%s %s %s %d %d %d %d %d %d ", pokemon[i].name, typeName1, typeName2, &pokemon[i].maxHP, &pokemon[i].attack, &pokemon[i].defense, &pokemon[i].spAtk, &pokemon[i].spDef, &pokemon[i].speed);

        // Set the types of the pokemon
        for (int j = 0; j < TYPE_EFFECT_COUNT - 1; j++)
        {
            if (strcmp(typeName1, types[j].name) == 0)
            {
                pokemon[i].types[0] = types[j];
            }

            if (strcmp(typeName2, types[j].name) == 0)
            {
                pokemon[i].types[1] = types[j];
            }
        }
        // If the second type is "-", set it to "None"
        if (strcmp(typeName2, "-") == 0)
        {
            strcpy(pokemon[i].types[1].name, "None");
        }

        // Set the current HP to max HP
        pokemon[i].currentHP = pokemon[i].maxHP;

        // Assign random moves to each pokemon
        for (int attempt = 0; attempt < 1; attempt++)
        {
            int moveIndex1 = rand() % (*moveCount);

            int moveIndex2 = rand() % (*moveCount);

            int moveIndex3 = rand() % (*moveCount);

            int moveIndex4 = rand() % (*moveCount);

            if (moveIndex1 != moveIndex2 && moveIndex1 != moveIndex3 && moveIndex1 != moveIndex4 &&
                moveIndex2 != moveIndex3 && moveIndex2 != moveIndex4 &&
                moveIndex3 != moveIndex4)
            {
                pokemon[i].moves[0] = moves[moveIndex1];
                pokemon[i].moves[1] = moves[moveIndex2];
                pokemon[i].moves[2] = moves[moveIndex3];
                pokemon[i].moves[3] = moves[moveIndex4];
            }
            else
            {
                attempt--;
            }
        }
    }

    *pokemonCount = pokemon_count;
    fclose(file);
    return pokemon;
}

void initialize(Type *types, Move **moves, int *moveCount, Pokemon **pokemons, int *pokemonCount, Player *player1, Player *player2)
{
    initializeTypes(types);
    *moves = initializeMoves(types, moveCount);
    *pokemons = initializePokemons(types, *moves, pokemonCount, moveCount);

    strcpy(player1->name, "Player 1");
    strcpy(player2->name, "Player 2");
    player1->currentIndex = 1;
    player2->currentIndex = 1;

    Pokemon *pool = *pokemons;
    int used[2 * TEAM_SIZE];

    // Initialize the used array to -1 to avoid using the same pokemon twice
    for (int i = 0; i < 2 * TEAM_SIZE; i++)
    {
        used[i] = -1;
    }

    for (int i = 0; i < 2 * TEAM_SIZE; i++)
    {
        int index = rand() % (*pokemonCount);

        // Check if the index has already been used
        for (int j = 0; j < 2 * TEAM_SIZE; j++)
        {
            if (index == used[j])
            {
                index = rand() % (*pokemonCount);
                j = -1;
            }
        }
        used[i] = index;

        // Firstly assign the pokemon to player1's team, then to player2's team
        if (i < TEAM_SIZE)
        {
            player1->Pokemons[i] = pool[index];
        }
        else
        {
            player2->Pokemons[i - TEAM_SIZE] = pool[index];
        }

        player1->position = (Position){0, 4};
        player2->position = (Position){9, 4};
    }
}

void freeMemory(Move *moves, Pokemon *pokemons)
{
    free(moves);
    free(pokemons);
}