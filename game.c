#include "battle_system.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define BOARD_SIZE 10

int calculateDistance(Position player1, Position player2)
{
    int player1X = player1.x;
    int player1Y = player1.y;

    int player2X = player2.x;
    int player2Y = player2.y;

    int distance = abs(player1X - player2X) + abs(player1Y - player2Y);

    return distance;
}

void printBoard(Player *player1, Player *player2)
{
    char *player1PokemonName;
    int player1PokemonHp;
    int player1PokemonCurrentHp;
    int Player1X;
    int Player1Y;

    char *player2PokemonName;
    int player2PokemonHp;
    int player2PokemonCurrentHp;
    int Player2X;
    int Player2Y;

    char Board[BOARD_SIZE + 1][BOARD_SIZE + 1] = {0};

    // Get the current Pokemon's name, HP and position for both players
    player1PokemonName = player1->Pokemons[player1->currentIndex - 1].name;
    player1PokemonHp = player1->Pokemons[player1->currentIndex - 1].maxHP;
    player1PokemonCurrentHp = player1->Pokemons[player1->currentIndex - 1].currentHP;
    Player1X = player1->position.x;
    Player1Y = player1->position.y;

    player2PokemonName = player2->Pokemons[player2->currentIndex - 1].name;
    player2PokemonHp = player2->Pokemons[player2->currentIndex - 1].maxHP;
    player2PokemonCurrentHp = player2->Pokemons[player2->currentIndex - 1].currentHP;
    Player2X = player2->position.x;
    Player2Y = player2->position.y;

    // Initialize the board with empty spaces and borders
    Board[0][0] = ' ';
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        Board[i + 1][0] = '0' + i;
        Board[0][i + 1] = '0' + i;
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            Board[i + 1][j + 1] = '.';
        }
    }

    // Set the players' positions on the board
    Board[Player1Y + 1][Player1X + 1] = '1';
    Board[Player2Y + 1][Player2X + 1] = '2';

    // Print the board
    for (int i = 0; i <= BOARD_SIZE; i++)
    {
        for (int j = 0; j <= BOARD_SIZE; j++)
        {
            printf("%c ", Board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    // Print the players' Pokemon information
    printf("1: %s HP %d/%d (%d,%d) \n", player1PokemonName, player1PokemonCurrentHp, player1PokemonHp, Player1X, Player1Y);
    printf("2: %s HP %d/%d (%d,%d) \n", player2PokemonName, player2PokemonCurrentHp, player2PokemonHp, Player2X, Player2Y);

    // Print the distance between the two players
    printf("Distance: %d \n", calculateDistance(player1->position, player2->position));
}

void applyDamage(Pokemon *attacker, Pokemon *defender, Move *move)
{
    int attack = attacker->attack;
    int defense = defender->defense;
    double effect1 = 1;
    double effect2 = 1;

    if (move->category == SPECIAL)
    {
        attack = attacker->spAtk;
        defense = defender->spDef;
    }

    // Find the type of
    for (int i = 0; i < TYPE_EFFECT_COUNT; i++)
    {
        TypeEffect *effect = &move->type.effects[i];

        if (strcmp(effect->defName, defender->types[0].name) == 0)
        {
            effect1 = effect->multiplier;
        }
        if (strcmp(effect->defName, defender->types[1].name) == 0)
        {
            effect2 = effect->multiplier;
        }
    }

    // Calculate STAB (if move type is the same type as the attacker's type)
    double stab = 1.0;
    if (strcmp(move->type.name, attacker->types[0].name) == 0 || strcmp(move->type.name, attacker->types[1].name) == 0)
    {
        stab = 1.5;
    }

    int damage = move->power * ((double)attack / defense) * effect1 * effect2 * stab;
    defender->currentHP -= damage;
}

void battleRound(Player *player1, Player *player2, RoundLog *roundLog)
{
    // Initialize variables to store player choices
    int choice1 = 0;
    int attackChoice1 = 0;
    int pokemonChoice1 = 0;
    int moveChoice1_1 = 0;
    int moveChoice1_2 = 0;
    char Player1Summary[ROUND_SUMMARY_SIZE] = "";

    int choice2 = 0;
    int attackChoice2 = 0;
    int pokemonChoice2 = 0;
    int moveChoice2_1 = 0;
    int moveChoice2_2 = 0;
    char Player2Summary[ROUND_SUMMARY_SIZE] = "";

    printBoard(player1, player2);

    // Get player1's choices
    printf("Player 1, choose your move:\n 1 - Attack\n 2 - Change Pokemon\n 3 - Move\n");
    scanf("%d", &choice1);
    while (choice1 > 3 || choice1 < 1)
    {
        printf("Invalid choice. Please try again.\n");
        scanf("%d", &choice1);
    }

    // Get player2's choices
    printf("Player 2, choose your move:\n 1 - Attack\n 2 - Change Pokemon\n 3 - Move\n");
    scanf("%d", &choice2);
    while (choice2 > 3 || choice2 < 1)
    {
        printf("Invalid choice. Please try again.\n");
        scanf("%d", &choice2);
    }

    // Learn player 1's following moves
    if (choice1 == 1)
    {
        for (int i = 0; i < MOVE_COUNT; i++)
        {
            printf("%d - %s (range: %d)\n", i + 1, player1->Pokemons[player1->currentIndex - 1].moves[i].name, player1->Pokemons[player1->currentIndex - 1].moves[i].range);
        }
        printf("Player 1, Please select a move: (1-4)\n");
        scanf("%d", &attackChoice1);
        while (attackChoice1 < 1 || attackChoice1 > 4)
        {
            printf("Invalid choice. Please try again.\n");
            scanf("%d", &attackChoice1);
        }
    }

    if (choice1 == 2)
    {
        for (int i = 0; i < TEAM_SIZE; i++)
        {
            if (player1->Pokemons[i].currentHP > 0)
            {
                printf("%d - %s \n", i + 1, player1->Pokemons[i].name);
            }
        }
        while (true)
        {
            printf("Player 1, Please select a Pokemon: (1-6)\n");
            scanf("%d", &pokemonChoice1);
            if (pokemonChoice1 >= 1 && pokemonChoice1 <= 6 && player1->Pokemons[pokemonChoice1 - 1].currentHP > 0)
            {
                break;
            }

            printf("Invalid choice. Please try again.\n");
        }
    }

    if (choice1 == 3)
    {
        while (true)
        {
            printf("Player 1, Please enter target x and y: ");
            scanf("%d %d", &moveChoice1_1, &moveChoice1_2);

            if (moveChoice1_1 >= 0 && moveChoice1_1 < BOARD_SIZE &&
                moveChoice1_2 >= 0 && moveChoice1_2 < BOARD_SIZE &&
                !(moveChoice1_1 == player2->position.x &&
                  moveChoice1_2 == player2->position.y))
            {
                Position target1 = {moveChoice1_1, moveChoice1_2};
                int distance = calculateDistance(player1->position, target1);

                if (distance >= 1 && distance <= 3)
                {
                    break;
                }
            }

            printf("Invalid move. Please try again.\n");
        }
    }

    // Learn player 2's following moves
    if (choice2 == 1)
    {
        for (int i = 0; i < MOVE_COUNT; i++)
        {
            printf("%d - %s (range: %d)\n", i + 1, player2->Pokemons[player2->currentIndex - 1].moves[i].name, player2->Pokemons[player2->currentIndex - 1].moves[i].range);
        }
        printf("Player 2, Please select a move: (1-4)\n");
        scanf("%d", &attackChoice2);
        while (attackChoice2 < 1 || attackChoice2 > 4)
        {
            printf("Invalid choice. Please try again.\n");
            scanf("%d", &attackChoice2);
        }
    }

    if (choice2 == 2)
    {
        for (int i = 0; i < TEAM_SIZE; i++)
        {
            if (player2->Pokemons[i].currentHP > 0)
            {
                printf("%d - %s \n", i + 1, player2->Pokemons[i].name);
            }
        }
        while (true)
        {
            printf("Player 2, Please select a Pokemon: (1-6)\n");
            scanf("%d", &pokemonChoice2);
            if (pokemonChoice2 >= 1 && pokemonChoice2 <= 6 && player2->Pokemons[pokemonChoice2 - 1].currentHP > 0)
            {
                break;
            }

            printf("Invalid choice. Please try again.\n");
        }
    }

    if (choice2 == 3)
    {
        while (true)
        {
            printf("Player 2, Please enter target x and y: ");
            scanf("%d %d", &moveChoice2_1, &moveChoice2_2);

            if (moveChoice2_1 >= 0 && moveChoice2_1 < BOARD_SIZE &&
                moveChoice2_2 >= 0 && moveChoice2_2 < BOARD_SIZE &&
                !(moveChoice2_1 == player1->position.x &&
                  moveChoice2_2 == player1->position.y))
            {
                Position target2 = {moveChoice2_1, moveChoice2_2};
                int distance = calculateDistance(player2->position, target2);

                if (distance >= 1 && distance <= 3)
                {
                    break;
                }
            }

            printf("Invalid move. Please try again.\n");
        }
    }

    // Update current Pokemon index if players choose to change Pokemon
    if (choice1 == 2)
    {
        player1->currentIndex = pokemonChoice1;
        sprintf(Player1Summary, " Player 1 switched to Pokemon %s\n", player1->Pokemons[pokemonChoice1 - 1].name);
    }

    if (choice2 == 2)
    {
        player2->currentIndex = pokemonChoice2;
        sprintf(Player2Summary, " Player 2 switched to Pokemon %s\n", player2->Pokemons[pokemonChoice2 - 1].name);
    }

    // Update players positions if they choose to move, based on their speed
    if (player1->Pokemons[player1->currentIndex - 1].speed > player2->Pokemons[player2->currentIndex - 1].speed)
    {
        if (choice1 == 3)
        {
            player1->position.x = moveChoice1_1;
            player1->position.y = moveChoice1_2;
            sprintf(Player1Summary, "Player 1 moved to (%d,%d)\n", moveChoice1_1, moveChoice1_2);
        }

        if (choice2 == 3 && !(moveChoice2_1 == player1->position.x && moveChoice2_2 == player1->position.y))
        {
            player2->position.x = moveChoice2_1;
            player2->position.y = moveChoice2_2;
            sprintf(Player2Summary, " Player 2 moved to (%d,%d)\n", moveChoice2_1, moveChoice2_2);
        }
    }
    else
    {
        if (choice2 == 3)
        {
            player2->position.x = moveChoice2_1;
            player2->position.y = moveChoice2_2;
            sprintf(Player2Summary, "--- Player 2 moved to (%d,%d)\n", moveChoice2_1, moveChoice2_2);
        }

        if (choice1 == 3 && !(moveChoice1_1 == player2->position.x && moveChoice1_2 == player2->position.y))
        {
            player1->position.x = moveChoice1_1;
            player1->position.y = moveChoice1_2;
            sprintf(Player1Summary, "Player 1 moved to (%d,%d)\n", moveChoice1_1, moveChoice1_2);
        }
    }

    // Apply damage if players choose to attack based on their speed and the distance between them

    Pokemon *pokemon1 = &player1->Pokemons[player1->currentIndex - 1];
    Pokemon *pokemon2 = &player2->Pokemons[player2->currentIndex - 1];
    int distance = calculateDistance(player1->position, player2->position);

    // Determine the order of attacks based on speed
    if (pokemon1->speed > pokemon2->speed)
    {
        if (choice1 == 1 && pokemon1->currentHP > 0)
        {
            Move *move = &pokemon1->moves[attackChoice1 - 1];

            if (move->range >= distance)
            {
                applyDamage(pokemon1, pokemon2, move);
                sprintf(Player1Summary, "Player 1 used %s on %s\n", move->name, pokemon2->name);
            }
            else
            {
                printf("%s is out of range! (distance %d, range %d)\n", move->name, distance, move->range);
                sprintf(Player1Summary, "Could not use %s on %s, due to out of range\n", move->name, pokemon2->name);
            }
        }

        if (choice2 == 1 && pokemon2->currentHP > 0)
        {
            Move *move = &pokemon2->moves[attackChoice2 - 1];

            if (move->range >= distance)
            {
                applyDamage(pokemon2, pokemon1, move);
                sprintf(Player2Summary, " Player 2 used %s on %s\n", move->name, pokemon1->name);
            }
            else
            {
                printf("%s is out of range! (distance %d, range %d)\n", move->name, distance, move->range);
                sprintf(Player2Summary, " Could not use %s on %s, due to out of range\n", move->name, pokemon1->name);
            }
        }
    }
    else
    {
        if (choice2 == 1 && pokemon2->currentHP > 0)
        {
            Move *move = &pokemon2->moves[attackChoice2 - 1];

            if (move->range >= distance)
            {
                applyDamage(pokemon2, pokemon1, move);
                sprintf(Player2Summary, " Player 2 used %s on %s\n", move->name, pokemon1->name);
            }
            else
            {
                printf("%s is out of range! (distance %d, range %d)\n", move->name, distance, move->range);
                sprintf(Player2Summary, " Could not use %s on %s, due to out of range\n", move->name, pokemon1->name);
            }
        }

        if (choice1 == 1 && pokemon1->currentHP > 0)
        {
            Move *move = &pokemon1->moves[attackChoice1 - 1];

            if (move->range >= distance)
            {
                applyDamage(pokemon1, pokemon2, move);
                sprintf(Player1Summary, "Player 1 used %s on %s\n", move->name, pokemon2->name);
            }
            else
            {
                printf("%s is out of range! (distance %d, range %d)\n", move->name, distance, move->range);
                sprintf(Player1Summary, "Could not use %s on %s, due to out of range\n", move->name, pokemon2->name);
            }
        }
    }
    // Check if any player's current Pokemon has fainted and switch to the next available Pokemon
    if (player1->Pokemons[player1->currentIndex - 1].currentHP <= 0)
    {
        strcat(Player1Summary, " Player 1's Pokemon fainted!");
        for (int i = 0; i < TEAM_SIZE; i++)
        {
            if (player1->Pokemons[i].currentHP > 0)
            {
                Position currentposition = player1->position;
                player1->currentIndex = i + 1;
                player1->position = currentposition;
                strcat(Player1Summary, " Switching to ");
                strcat(Player1Summary, player1->Pokemons[i].name);
                strcat(Player1Summary, "\n");
                break;
            }
        }
    }
    if (player2->Pokemons[player2->currentIndex - 1].currentHP <= 0)
    {
        strcat(Player2Summary, " Player 2's Pokemon fainted!");
        for (int i = 0; i < TEAM_SIZE; i++)
        {
            if (player2->Pokemons[i].currentHP > 0)
            {
                Position currentposition = player2->position;
                player2->currentIndex = i + 1;
                player2->position = currentposition;
                strcat(Player2Summary, " Switching to ");
                strcat(Player2Summary, player2->Pokemons[i].name);
                strcat(Player2Summary, "\n");
                break;
            }
        }
    }
    // Update the round log with the summary of the round
    strcat(Player1Summary, Player2Summary);
    strcpy(roundLog->summary, Player1Summary);
}

void game(Player *player1, Player *player2)
{

    int roundNumber = 0;
    RoundLog *roundLog = NULL;
    // Start the round loop, which continues until one player has no remaining Pokemon
    while (true)
    {
        RoundLog *newLog = realloc(roundLog, (roundNumber + 1) * sizeof *roundLog);
        if (newLog == NULL)
        {
            printf("Error allocating battle history.\n");
            free(roundLog);
            return;
        }

        roundLog = newLog;
        roundLog[roundNumber].roundNumber = roundNumber + 1;
        battleRound(player1, player2, &newLog[roundNumber]);
        roundNumber++;

        // Check if any player has won
        int player1AlivePokemons = 0;
        int player2AlivePokemons = 0;

        for (int i = 0; i < TEAM_SIZE; i++)
        {
            if (player1->Pokemons[i].currentHP > 0)
            {
                player1AlivePokemons++;
            }
            if (player2->Pokemons[i].currentHP > 0)
            {
                player2AlivePokemons++;
            }
        }

        if (player1AlivePokemons == 0)
        {
            printf("\nPlayer 2 wins!\n");
            break;
        }
        else if (player2AlivePokemons == 0)
        {
            printf("\nPlayer 1 wins!\n");
            break;
        }
    }

    // Print the round summaries after the game has ended
    for (int i = 0; i < roundNumber; i++)
    {
        printf("Round %d: %s\n", roundLog[i].roundNumber, roundLog[i].summary);
    }
    free(roundLog);
}