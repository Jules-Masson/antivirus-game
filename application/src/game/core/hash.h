#pragma once

#include "settings.h"
#include "game/core/game_core.h"
typedef unsigned int uint32;

#define GAME_GRID_SIZE 7
#define GAME_MAX_PIECE 9

typedef struct HashEntry
{
    struct HashEntry* next;
    char* key;
    void* value;
}HashEntry;

typedef struct HashMap
{
    int size;
    int capacity;
    HashEntry** entries;
}HashMap;

static uint64_t hash_state(GameCore* game);
//créer un hash
HashMap* HashMap_create(int capacity);
// ajoute grill
void HashMap_addGrill(HashMap* map, GameCore* game);
// vérifier si l'index est déjà la
bool HashMap_grillAlreadyHere(HashMap* map, GameCore* game);
void HashMap_destroy(HashMap* map);
void HashMap_printStats(HashMap* map);
