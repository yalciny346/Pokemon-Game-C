#ifndef BATTLE_SYSTEM_H
#define BATTLE_SYSTEM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants Configuration
#define NAME_SIZE 50
#define TYPE_EFFECT_COUNT 19
#define POKEMON_TYPE_COUNT 2
#define MOVE_COUNT 4
#define TEAM_SIZE 6
#define ROUND_SUMMARY_SIZE 200

typedef enum
{
    PHYSICAL,
    SPECIAL
} MoveCategory;

typedef struct
{
    char atkName[NAME_SIZE];
    char defName[NAME_SIZE];
    double multiplier;
} TypeEffect;

typedef struct
{
    char name[NAME_SIZE];
    TypeEffect effects[TYPE_EFFECT_COUNT];
} Type;

typedef struct
{
    char name[NAME_SIZE];
    Type type;
    MoveCategory category;
    double power;
    int range;
} Move;

typedef struct
{
    int x;
    int y;
} Position;

typedef struct
{
    char name[NAME_SIZE];
    Type types[POKEMON_TYPE_COUNT];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[MOVE_COUNT];
} Pokemon;

typedef struct
{
    char name[NAME_SIZE];
    Pokemon Pokemons[TEAM_SIZE];
    int currentIndex;
    Position position;
} Player;

typedef struct
{
    int roundNumber;
    char summary[ROUND_SUMMARY_SIZE];
} RoundLog;

void initializeTypes(Type *type);
Move *initializeMoves(Type *types, int *moveCount);
Pokemon *initializePokemons(Type *types, Move *moves, int *pokemonCount, int *moveCount);
void initialize(Type *types, Move **moves, int *moveCount, Pokemon **pokemons, int *pokemonCount, Player *player1, Player *player2);

int calculateDistance(Position player1, Position player2);
void printBoard(Player *player1, Player *player2);
void applyDamage(Pokemon *attacker, Pokemon *defender, Move *move);
void battleRound(Player *player1, Player *player2, RoundLog *roundLog);
void game(Player *player1, Player *player2);
#endif