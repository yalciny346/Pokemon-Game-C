#include <stdio.h>
#include "battle_system.h"

int main()
{

    Type types[18];
    Move *moves = NULL;
    Pokemon *pokemons = NULL;
    int moveCount = 0, pokemonCount = 0;
    Player player1, player2;

    initialize(types, &moves, &moveCount, &pokemons, &pokemonCount, &player1, &player2);

    game(&player1, &player2);
    free(pokemons);
    free(moves);

    return 0;
}