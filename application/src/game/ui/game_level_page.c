/*
    Copyright (c) Arnaud BANNIER, Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#include "game/ui/game_level_page.h"
#include "game/ui/game_ui_manager.h"
#include "game/scene.h"
#include "common/ui_style.h"

static void GameLevelPage_onClick(void* selectable)
{
    GameLevelPage* self = (GameLevelPage*)UISelectable_getUserData(selectable);
    assert(self && "self must not be NULL");

    int action = UISelectable_getUserId(selectable);
    assert(action >= 0 && action < GAME_UI_ACTION_COUNT && "Invalid action id");

    self->m_nextAction = action;

    printf("Button clicked: %s\n", UIObject_getObjectName(selectable));
}

GameLevelPage* GameLevelPage_create(Scene* scene, GameUIManager* manager)
{
    UICanvas* canvas = manager->m_canvas;
    AssetManager* assets = Scene_getAssetManager(scene);
    UIRect rect = { 0 };
    TTF_Font* font = NULL;

    GameLevelPage* self = (GameLevelPage*)calloc(1, sizeof(GameLevelPage));
    AssertNew(self);

    self->m_manager = manager;
    self->m_scene = scene;
    self->m_mainPanel = UIObject_create("main-panel");
    self->m_nextAction = GAME_UI_ACTION_NONE;
    self->m_focusManager = UIFocusManager_create();
    UIFocusManager_setCanvas(self->m_focusManager, canvas);

    UIObject_setParent(self->m_mainPanel, canvas);
    rect.anchorMin = Vec2_set(0.5f, 0.0f);
    rect.anchorMax = Vec2_set(0.5f, 1.0f);
    rect.offsetMin = Vec2_set(-300.f, 50.0f);
    rect.offsetMax = Vec2_set(-200.0f, 50.0f);
    UIObject_setRect(self->m_mainPanel, rect);

    UIGridLayout* layout = UIGridLayout_create("main-layout", 4, 1);
    UIObject_setParent(layout, self->m_mainPanel);
    UIGridLayout_setRowSizes(layout, 25.0f);
    UIGridLayout_setRowSpacings(layout, 5.f);
    UIGridLayout_setRowSpacing(layout, 0, 20.f);

    font = AssetManager_getFont(assets, FONT_BIG_BOLD);
    UILabel* label = UILabel_create("title-label", font);
    UILabel_setTextString(label, "Level");
    UILabel_setAnchor(label, Vec2_anchor_center);
    UIGridLayout_addObject(layout, label, 0, 0, 1, 1);

    const char* buttonNames[3] = { "Level-button", "settings-button", "quit-button" };
    GameUIAction buttonActions[3] = {
        GAME_UI_ACTION_RESET,
        GAME_UI_ACTION_OPEN_TITLE,
        GAME_UI_ACTION_QUIT
    };
    const char* buttonLabels[3] = { "Reset", "Back", "Quit" };
    font = AssetManager_getFont(assets, FONT_NORMAL);
    for (int i = 0; i < 3; ++i)
    {
        UIButton* button = UIButton_create(buttonNames[i], font);
        UIButton_setLabelString(button, buttonLabels[i]);
        UIButton_setOnClickCallback(button, GameLevelPage_onClick);
        UISelectable_setUserData(button, self);
        UISelectable_setUserId(button, (int)buttonActions[i]);
        UIStyle_setDefaultButton(button);
        UIGridLayout_addObject(layout, button, i + 1, 0, 1, 1);
        UIFocusManager_addSelectable(self->m_focusManager, button);
        if (i == 0)
        {
            UIFocusManager_setFocused(self->m_focusManager, button);
        }
    }

    return self;
}

void GameLevelPage_destroy(GameLevelPage* self)
{
    if (!self) return;

    UIObject_destroy(self->m_mainPanel);
    UIFocusManager_destroy(self->m_focusManager);

    free(self);
}

void GameLevelPage_update(GameLevelPage* self, UIInput* input)
{
    UIFocusManager_update(self->m_focusManager, input);
    switch (self->m_nextAction)
    {
    case GAME_UI_ACTION_RESET:
        self->m_scene->m_gameGraphics->m_gameCore = g_gameConfig.initCore;
        break;
    case GAME_UI_ACTION_OPEN_TITLE:
        
        self->m_manager->m_nextAction = GAME_UI_ACTION_OPEN_TITLE;
        break;
    case GAME_UI_ACTION_QUIT:
        Scene_quit(self->m_scene);
        break;
    default:
        break;
    }
    self->m_nextAction = GAME_UI_ACTION_NONE;
}
