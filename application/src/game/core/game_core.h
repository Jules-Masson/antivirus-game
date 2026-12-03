/*
Copyright(c) Arnaud BANNIER, Nicolas BODIN.
Licensed under the MIT License.
See LICENSE.md in the project root for license information.
*/

#pragma once

#include "settings.h"


#define GAME_GRID_SIZE 7
#define GAME_MAX_PIECE 9

typedef struct Position
{
    int x;
    int y;
} Position;

typedef enum
{
    VIRUS, DIAG, TRIANGLE, VERTICAL, VERTICAL2, HORIZONTAL, ANGLE, GUN1, GUN2, POINT1, POINT2
} PieceType;

typedef enum
{
    HAUT,
    GAUCHE,
    DROITE,
    BAS
} PieceRotate;

typedef struct Piece
{
    Position tab_pos[3];
    PieceType type;
    PieceRotate rotate;
    int index;
    int size;
} Piece;

typedef struct List_piece
{
    Piece list_piece[GAME_MAX_PIECE];
    int count;
} List_piece;

typedef struct GameCore
{
    int todo;
    int grid[GAME_GRID_SIZE][GAME_GRID_SIZE];
    List_piece pieces;
} GameCore;

Piece GameCore_createPiece(int id, PieceType type, int x, int y, int rotation);
void GameCore_init(GameCore* game, int levelId);
bool GameCore_addPiece(GameCore * game, Piece p);
bool GameCore_canMovePiece(GameCore * game, int piece_idx, int dx, int dy);
bool GameCore_movePiece(GameCore * game, int piece_idx, int dx, int dy);
bool GameCore_rotatePiece(GameCore * game, int piece_idx);
bool GameCore_victory(GameCore* game, int pieceIndex);

static void update_grid(GameCore * game);
void init_game(GameCore * game);
static void define_basicForm(Piece * p, int x, int y);
static void appliquer_rotation(Piece * p); 
