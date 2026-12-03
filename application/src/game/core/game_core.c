/*
    Copyright (c) Arnaud BANNIER, Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#include "game_core.h"
#include <stdio.h>

// Vide la grille et la remplit selon la position actuelle des pièces
static void update_grid(GameCore* game)
{
    for (int y = 0; y < GAME_GRID_SIZE; y++)
    {
        for (int x = 0; x < GAME_GRID_SIZE; x++)
        {
            game->grid[y][x] = -1;
        }
    }
    // Place piece
    for (int i = 0; i < game->pieces.count; i++)
    {
        Piece* p = &game->pieces.list_piece[i];
        for (int j = 0; j < p->size; j++)
        {
            int px = p->tab_pos[j].x;
            int py = p->tab_pos[j].y;

            if (px >= 0 && px < GAME_GRID_SIZE && py >= 0 && py < GAME_GRID_SIZE)
            {
                game->grid[py][px] = p->index;
            }
        }
    }
}

void init_game(GameCore* game)
{
    game->pieces.count = 0;
    update_grid(game);
}


static void define_basicForm(Piece* p, int x, int y)
{
    p->tab_pos[0].x = x;
    p->tab_pos[0].y = y;

    switch (p->type)
    {
    case VIRUS:
    case DIAG:
        p->size = 2;
        p->tab_pos[1] = (Position){ x + 1, y + 1 };
        break;

    case TRIANGLE:
        p->size = 3;
        p->tab_pos[1] = (Position){ x - 1, y + 1 };
        p->tab_pos[2] = (Position){ x + 1, y + 1 };
        break;

    case VERTICAL:
    case VERTICAL2:
        p->size = 2;
        p->tab_pos[1] = (Position){ x, y + 2 };
        break;

    case HORIZONTAL:
        p->size = 3;
        p->tab_pos[1] = (Position){ x - 2, y };
        p->tab_pos[2] = (Position){ x + 2, y };
        break;

    case ANGLE:
        p->size = 3;
        p->tab_pos[1] = (Position){ x - 2, y };
        p->tab_pos[2] = (Position){ x , y + 2 };
        break;

    case GUN1:
        p->size = 3;
        p->tab_pos[1] = (Position){ x - 1, y - 1 };
        p->tab_pos[2] = (Position){ x , y + 2 };
        break;

    case GUN2:
        p->size = 3;
        p->tab_pos[1] = (Position){ x + 1, y - 1 };
        p->tab_pos[2] = (Position){ x , y + 2 };
        break;
    case POINT1:
    case POINT2:
        p->size = 1;
        break;

    default:
        p->size = 1;
        break;
    }
}

// Applique une rotation de 90 degrés autour du pivot (tab_pos[0])
static void appliquer_rotation(Piece* p)
{
    int pivot_x = p->tab_pos[0].x;
    int pivot_y = p->tab_pos[0].y;
    for (int k = 1; k < p->size; k++)
    {
        int rel_x = p->tab_pos[k].x - pivot_x;
        int rel_y = p->tab_pos[k].y - pivot_y;
        // Rotation 90 degrés horaire
        int rot_x = -rel_y;
        int rot_y = rel_x;
        p->tab_pos[k].x = pivot_x + rot_x;
        p->tab_pos[k].y = pivot_y + rot_y;
    }
}

Piece GameCore_createPiece(int id, PieceType type, int x, int y, int rotation_state)
{
    Piece p;
    p.index = id;
    p.type = type;
    p.rotate = rotation_state % 4;
    define_basicForm(&p, x, y);
    for (int i = 0; i < p.rotate; i++)
    {
        appliquer_rotation(&p);
    }
    return p;
}

void GameCore_init(GameCore* game, int levelId)
{
    init_game(game);
    Piece virus = GameCore_createPiece(0, VIRUS, 0, 0, 0);    
    
    Piece diag = GameCore_createPiece(1, DIAG, 0, 0, 0);

    Piece triangle = GameCore_createPiece(2, TRIANGLE, 0, 0, 0);

    Piece angle = GameCore_createPiece(3, ANGLE, 0, 0, 0);

    Piece vertical1 = GameCore_createPiece(4, VERTICAL, 0, 0, 0);

    Piece vertical2 = GameCore_createPiece(5, VERTICAL2, 0, 0, 0);

    Piece horizontal = GameCore_createPiece(6, HORIZONTAL, 0, 0, 0);

    Piece gun1 = GameCore_createPiece(7, GUN1, 0, 0, 0);

    Piece gun2 = GameCore_createPiece(8, GUN2, 0, 0, 0);
    
    Piece point = GameCore_createPiece(9, POINT1, 0, 0, 0);

    Piece point2 = GameCore_createPiece(9, POINT2, 0, 0, 0);

    switch (levelId)
    {
    case (0):
            virus = GameCore_createPiece(0, VIRUS, 3, 3, 0);
            GameCore_addPiece(game, virus);
            angle = GameCore_createPiece(3, ANGLE, 2, 2, 3);
            GameCore_addPiece(game, angle);
            point = GameCore_createPiece(9, POINT1, 5, 5, 0);
            GameCore_addPiece(game, point);
            break;
    case (1):
            virus = GameCore_createPiece(0, VIRUS, 2, 2, 0);
            GameCore_addPiece(game, virus);
            gun2 = GameCore_createPiece(8, GUN2, 1, 5, 3);
            GameCore_addPiece(game, gun2);
            triangle = GameCore_createPiece(2, TRIANGLE, 0, 2, 3);
            GameCore_addPiece(game, triangle);
            point = GameCore_createPiece(9, POINT1, 3, 1, 0);
            GameCore_addPiece(game, point);
            point2 = GameCore_createPiece(9, POINT2, 6, 6, 0);
            GameCore_addPiece(game, point2);
            break;
    case (2):
            virus = GameCore_createPiece(0, VIRUS, 5, 5, 0);
            GameCore_addPiece(game, virus);
            triangle = GameCore_createPiece(2, TRIANGLE, 6, 2, 1);
            GameCore_addPiece(game, triangle);
            gun1 = GameCore_createPiece(7, GUN1, 3, 1, 0);
            GameCore_addPiece(game, gun1);
            vertical1 = GameCore_createPiece(4, VERTICAL, 1, 3, 0);
            GameCore_addPiece(game, vertical1);
            vertical2 = GameCore_createPiece(5, VERTICAL2, 2, 6, 1);
            GameCore_addPiece(game, vertical2);
            angle = GameCore_createPiece(3, ANGLE, 4, 4, 1);
            GameCore_addPiece(game, angle);
            break;
            
    }
}

bool GameCore_addPiece(GameCore* game, Piece p)
{
    // Vérifier si collision à l'ajout
    for (int k = 0; k < p.size; k++)
    {
        if (p.tab_pos[k].x < 0 || p.tab_pos[k].x >= GAME_GRID_SIZE || p.tab_pos[k].y < 0 || p.tab_pos[k].y >= GAME_GRID_SIZE) return false; // hors grille
        if (game->grid[p.tab_pos[k].y][p.tab_pos[k].x] != -1) return false; // Déjà occupé
    }
    game->pieces.list_piece[game->pieces.count] = p; // ajoute la piece dans la liste des pieceq
    game->pieces.count++;
    update_grid(game);
    return true;
}

bool GameCore_canMovePiece(GameCore* game, int piece_idx, int dx, int dy)
{
    Piece* p = &game->pieces.list_piece[piece_idx];
    for (int k = 0; k < p->size; k++)
    {
        int newx = p->tab_pos[k].x + dx;
        int newy = p->tab_pos[k].y + dy;
        // verifier si ça dépasse la limite de la grille
        if (newx < 0 || newx >= GAME_GRID_SIZE || newy < 0 || newy >= GAME_GRID_SIZE) return false;
        // Collision avec autre piece
        int id_case = game->grid[newy][newx];
        if (id_case != -1 && id_case != p->index || p->type==POINT1 || p->type == POINT2) return false;
    }
    return true;
} 

bool GameCore_movePiece(GameCore* game, int piece_idx, int dx, int dy)
{
    if (abs(dx) != 1 || abs(dy) != 1)return false;
    if (!GameCore_canMovePiece(game, piece_idx, dx, dy)) return false;
    Piece* p = &game->pieces.list_piece[piece_idx];
    for (int k = 0; k < p->size; k++)
    {
        p->tab_pos[k].x += dx;
        p->tab_pos[k].y += dy;
    }
    update_grid(game);
    return true;
}

// Fonction pour faire tourner une pièce existante sur le plateau
bool GameCore_rotatePiece(GameCore* game, int piece_idx)
{
    Piece* p = &game->pieces.list_piece[piece_idx];
    // Copie pour tester
    Piece temp = *p;
    // Appliquer rotation sur copie
    appliquer_rotation(&temp);
    temp.rotate = (temp.rotate + 1) % 4;
    // Vérifier validité
    for (int k = 0; k < temp.size; k++)
    {
        int x = temp.tab_pos[k].x;
        int y = temp.tab_pos[k].y;
        // Limite grill
        if (x < 0 || x >= GAME_GRID_SIZE || y < 0 || y >= GAME_GRID_SIZE) return false;
        // Collisions sois elle même
        if (game->grid[y][x] != -1 && game->grid[y][x] != p->index) return false;
    }
    *p = temp;
    update_grid(game);
    return true;
}

bool GameCore_victory(GameCore* game, int pieceIndex)
{
    Piece* p = &game->pieces.list_piece[pieceIndex];
    bool win = false;
    for (int k = 0; k < p->size; k++)
    {
        if (p->tab_pos[k].x == 0 && p->tab_pos[k].y == 0 && p->index == 0) win = true;
    }
    update_grid(game);
    return win;
}

