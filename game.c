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