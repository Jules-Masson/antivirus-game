/*
    Copyright (c) MASSON Jules.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#include "game/core/hash.h"
#include "game_core.h"

static uint64_t hash_state(GameCore* game)
{
    uint64_t hash = 0;
    for (int i = 0; i < game->pieces.count; i++)
    {
        Piece* p = &game->pieces.list_piece[i];
        for (int j = 0; j < p->size; j++)
        {
            hash ^= (uint64_t)(p->tab_pos[j].x);
            hash = hash * 0xbf58476d1ce4e5b9ULL + 0x9e3779b97f4a7c15ULL;
            hash ^= (uint64_t)(p->tab_pos[j].y);
            hash = hash * 0xbf58476d1ce4e5b9ULL + 0x9e3779b97f4a7c15ULL;
        }
    }
    return hash;
}

HashMap* HashMap_create(int capacity)
{
    HashMap* map = (HashMap*)calloc(1, sizeof(HashMap));
    AssertNew(map);
    map->capacity = capacity;
    map->entries = (HashEntry**)calloc(capacity, sizeof(HashEntry*));
    AssertNew(map->entries);
    return map;
}

void HashMap_addGrill(HashMap* map, GameCore* game)
{
    uint64_t hash = hash_state(game);
    char key[32];
    sprintf(key, "%llu", hash);
    int index = hash % map->capacity;
    HashEntry* entry = map->entries[index];
    while (entry)
    {
        if (strcmp(entry->key, key) == 0)return;
        entry = entry->next;
    }

    HashEntry* new_entry = (HashEntry*)calloc(1, sizeof(HashEntry));
    AssertNew(new_entry);
    new_entry->key = (char*)calloc(strlen(key) + 1, sizeof(char));
    AssertNew(new_entry->key);
    strcpy(new_entry->key, key);
    new_entry->value = NULL;
    new_entry->next = map->entries[index];

    map->entries[index] = new_entry;
    map->size++;
}

bool HashMap_grillAlreadyHere(HashMap* map, GameCore* game)
{
    uint64_t hash = hash_state(game);
    char key[32];
    sprintf(key, "%llu", hash);
    int index = hash % map->capacity;
    HashEntry* entry = map->entries[index];
    while (entry)
    {
        if (strcmp(entry->key, key) == 0)return true;
        entry = entry->next;
    }
    return false;
}

void HashMap_destroy(HashMap* map)
{
    if (!map) return;

    for (int i = 0; i < map->capacity; i++)
    {
        HashEntry* entry = map->entries[i];
        while (entry)
        {
            HashEntry* next = entry->next;
            free(entry->key);
            free(entry);
            entry = next;
        }
    }

    free(map->entries);
    free(map);
}


void HashMap_printStats(HashMap* map)
{
    printf("=== HashMap Stats ===\n");
    printf("Size: %d\n", map->size);
    printf("Capacity: %d\n", map->capacity);
    printf("Load factor: %.2f%%\n", (float)map->size / map->capacity * 100);

    int max_chain = 0;
    int empty_buckets = 0;

    for (int i = 0; i < map->capacity; i++)
    {
        int chain_length = 0;
        HashEntry* entry = map->entries[i];

        if (!entry)
        {
            empty_buckets++;
        }

        while (entry)
        {
            chain_length++;
            entry = entry->next;
        }

        if (chain_length > max_chain)
        {
            max_chain = chain_length;
        }
    }

    printf("Empty buckets: %d\n", empty_buckets);
    printf("Max chain length: %d\n", max_chain);
    printf("====================\n");
}
