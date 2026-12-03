/*
    Copyright (c) Arnaud BANNIER, Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/


#include "common/assets.h"
#include "common/common.h"
#include "game/input.h"
#include "game/scene.h"
#include "game/game_config.h"
#include "game/core/game_core.h"
#include <math.h>

static bool GameGraphics_isCellValid(int row, int col)
{
    return (abs(col - row) % 2) == 0;
}

static SDL_Color pieceColor(int pieceID)
{
    switch (pieceID)
    {
    case 0: return g_colors.red9;
    case 1: return g_colors.cyan7;
    case 2: return g_colors.orange6;
    case 3: return g_colors.pink5;
    case 4: return g_colors.green8;
    case 5: return g_colors.blue7;
    case 6: return g_colors.violet6;
    case 7: return g_colors.lime6;
    case 8: return g_colors.yellow5;
    case 9: return g_colors.white;
    default: return g_colors.gray8;
    }
}

GameGraphics* GameGraphics_create(Scene* scene)
{
    GameGraphics* self = (GameGraphics*)calloc(1, sizeof(GameGraphics));
    
    AssertNew(self);

    self->m_scene = scene;
    self->m_padding = Vec2_set(0.0f, 0.0f);
    self->m_spacing = Vec2_set(0.1f, 0.1f);
    self->m_gridAABB.lower = Vec2_add(Vec2_set(-4.f, -4.f), Vec2_set(8.0f, 4.5f));
    self->m_gridAABB.upper = Vec2_add(Vec2_set(+4.f, +4.f), Vec2_set(8.0f, 4.5f));
    self->m_enabled = false;

    self->m_selectedRowIndex = -1;
    self->m_selectedColIndex = -1;
    self->m_selectedPieceIndex = -1;

    AssetManager* assets = Scene_getAssetManager(scene);
    SpriteSheet* spriteSheet = AssetManager_getSpriteSheet(assets, SPRITE_GAME);
    AssertNew(spriteSheet);
    self->m_spriteRabbit = SpriteSheet_getGroupByName(spriteSheet, "rabbit");
    AssertNew(self->m_spriteRabbit);
    self->m_hashMap = HashMap_create(10000);
    HashMap_addGrill(self->m_hashMap, &self->m_gameCore);
    printf("Etat initial ajoute\n");


    return self;
}

void GameGraphics_destroy(GameGraphics* self)
{
    if (!self) return;
    free(self);
}

static void GameGraphics_updateCells(GameGraphics* self)
{
    float totalPaddingX = self->m_padding.x * 2.f;
    float totalPaddingY = self->m_padding.y * 2.f;
    float totalSpacingX = self->m_spacing.x * (GAME_GRID_SIZE - 1);
    float totalSpacingY = self->m_spacing.y * (GAME_GRID_SIZE - 1);
    Vec2 gridSize = AABB_getSize(&(self->m_gridAABB));
    float cellW = (gridSize.x - totalPaddingX - totalSpacingX) / GAME_GRID_SIZE;
    float cellH = (gridSize.y - totalPaddingY - totalSpacingY) / GAME_GRID_SIZE;

    for (int i = 0; i < GAME_GRID_SIZE; i++)
    {
        for (int j = 0; j < GAME_GRID_SIZE; j++)
        {
            float cellX = self->m_gridAABB.lower.x + self->m_padding.x + j * (cellW + self->m_spacing.x);
            float cellY = self->m_gridAABB.lower.y + self->m_padding.y + i * (cellH + self->m_spacing.y);
            self->m_cells[GAME_GRID_SIZE - 1 - i][j].lower = Vec2_set(cellX, cellY);
            self->m_cells[GAME_GRID_SIZE - 1 - i][j].upper = Vec2_set(cellX + cellW, cellY + cellH);
        }
    }
}


void GameGraphics_update(GameGraphics* self)
{
    assert(self && "self must not be NULL");

    if (!self->m_enabled) return;

    Scene* scene = self->m_scene;
    Input* input = Scene_getInput(scene);
    Camera* camera = Scene_getCamera(scene);

    GameGraphics_updateCells(self);

    Vec2 mouseWorldPos = { 0 };
    Camera_viewToWorld(camera, input->mouse.position.x, input->mouse.position.y, &mouseWorldPos);

    if (!input->mouse.leftPressed) return;

    int clickedRow = -1;
    int clickedCol = -1;
    self->m_victory = 0;
    for (int i = 0; i < GAME_GRID_SIZE; i++)
    {
        for (int j = 0; j < GAME_GRID_SIZE; j++)
        {
            AABB* cell = &self->m_cells[i][j];
            if (GameGraphics_isCellValid(i, j) && AABB_containsPoint(cell, mouseWorldPos) )
            {
                clickedRow = i;
                clickedCol = j;
            }
        }
    }

    if (clickedRow == -1 || clickedCol == -1) return;

    int pieceID = self->m_gameCore.grid[clickedRow][clickedCol];
    if (pieceID != -1)
    {
        for (int i = 0; i < self->m_gameCore.pieces.count; i++) // on cherche quelles pieces est selectoinné
        {
            if (self->m_gameCore.pieces.list_piece[i].index == pieceID)
            {
                self->m_selectedPieceIndex = i;
                self->m_selectedColIndex = clickedCol;
                self->m_selectedRowIndex = clickedRow;
            }
        }
    }

    printf("%d", self->m_selectedPieceIndex );
    if (self->m_selectedPieceIndex != -1)// si une pièce est sélectionné, on récupère sa struct et on la deplace la ou elle est souhaiter
    {


        int dx = clickedCol - self->m_selectedColIndex;
        int dy = clickedRow - self->m_selectedRowIndex;
        Piece* p = &self->m_gameCore.pieces.list_piece[self->m_selectedPieceIndex];

        if (dx != 0 || dy != 0)
        {
            if (GameCore_canMovePiece(&self->m_gameCore, self->m_selectedPieceIndex, dx, dy)&& abs(dx) <= 1 || abs(dy) <= 1)
            {

                     GameCore_movePiece(&self->m_gameCore, self->m_selectedPieceIndex, dx, dy);

                     self->m_selectedColIndex = clickedCol;
                     self->m_selectedRowIndex = clickedRow;
            }
            else
            {
                self->m_selectedPieceIndex = -1;
            }
        }

    }
     
    if (GameCore_victory(&self->m_gameCore, self->m_selectedPieceIndex)) self->m_victory = 1;

    
}


void GameGraphics_render(GameGraphics* self)
{
    assert(self && "self must not be NULL");

    Scene* scene = self->m_scene;
    Camera* camera = Scene_getCamera(scene);
    Input* input = Scene_getInput(scene);
    float scale = Camera_getWorldToViewScale(camera);
    int victory = self->m_victory;
    SDL_FRect rect = { 0 };
    if (victory == 1)
    {
        for (int i = 0; i < GAME_GRID_SIZE; i++)
        {
            for (int j = 0; j < GAME_GRID_SIZE; j++)
            {
                AABB* cellAABB = &(self->m_cells[i][j]);
                rect.x = Camera_worldToViewX(camera, cellAABB->lower.x);
                rect.y = Camera_worldToViewY(camera, cellAABB->upper.y);
                rect.w = (cellAABB->upper.x - cellAABB->lower.x) * scale;
                rect.h = (cellAABB->upper.y - cellAABB->lower.y) * scale;

                bool valid = GameGraphics_isCellValid(i, j);
                SDL_Color color = g_colors.green5;
                SDL_SetRenderDrawColor(g_renderer, color.r, color.g, color.b, 255);
                SDL_RenderFillRect(g_renderer, &rect);
                int pieceID = self->m_gameCore.grid[i][j];


            }
        }
    }
    else
    {
        for (int i = 0; i < GAME_GRID_SIZE; i++)
        {
            for (int j = 0; j < GAME_GRID_SIZE; j++)
            {
                AABB* cellAABB = &(self->m_cells[i][j]);
                rect.x = Camera_worldToViewX(camera, cellAABB->lower.x);
                rect.y = Camera_worldToViewY(camera, cellAABB->upper.y);
                rect.w = (cellAABB->upper.x - cellAABB->lower.x) * scale;
                rect.h = (cellAABB->upper.y - cellAABB->lower.y) * scale;

                bool valid = GameGraphics_isCellValid(i, j);
                SDL_Color color = valid ? g_colors.gray8 : g_colors.gray3;
                SDL_SetRenderDrawColor(g_renderer, color.r, color.g, color.b, 255);
                SDL_RenderFillRect(g_renderer, &rect);
                int pieceID = self->m_gameCore.grid[i][j];

                if (pieceID != -1)
                {
                    SDL_Color pc = pieceColor(pieceID);
                    SDL_SetRenderDrawColor(g_renderer, pc.r, pc.g, pc.b, 255);
                    SDL_RenderFillRect(g_renderer, &rect);
                    //printf("%d", (self->m_selectedColIndex));
                    //printf("%d", (self->m_selectedRowIndex));
                    //printf(" |%d |", (self->m_cells[i][j]));
                    //if (&(self->m_cells[i][j]) == &(self->m_cells[self->m_selectedRowIndex][self->m_selectedColIndex]))
                    //{
                    //    SDL_Color select = pieceColor(5);
                    //}
                }

                if (i == self->m_selectedRowIndex && j == self->m_selectedColIndex)
                {
                    //SDL_SetRenderDrawColor(g_renderer, 255, 255, 255, 100);
                    //SDL_RenderFillRect(g_renderer, &rect);

                    rect.w /= 3;
                    rect.h /= 3;
                    rect.x += rect.w;
                    rect.y += rect.h;
                    SDL_SetRenderDrawColor(g_renderer, 255, 255, 255, 255);
                    SDL_RenderFillRect(g_renderer, &rect);
                }
            }
        }
    }
}
