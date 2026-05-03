/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#include "Game.h"
#include "GameConfig.h"
#include "WindowStyle.h"

#include "GameScene.h"
#include "ThemeScene.h"
#include "ModalScene.h"
#include "TitleScene.h"
#include "RoomScene.h"
#include "LoadingScene.h"
#include "ResultScene.h"
#include "UIScene.h"
#include "NetworkSystemCtx.h"
#include "LLmUtils.h"
#include "llama.h"
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    Game game(GameConfig(
        /* width: */           2048,
        /* height: */          1024,
        /* title: */           "_Question pour un champion_",
        /* windowStyle: */     WindowStyle::DEFAULT,
        /* backgroundColor: */ sf::Color::Black
    ));

    game.scene.add("title-scene", new TitleScene(&game), true, std::any());
    game.scene.add("modal-scene", new ModalScene(&game), false, std::any());
    game.scene.add("theme-scene", new ThemeScene(&game), false, std::any());
    game.scene.add("loading-scene", new LoadingScene(&game), false, std::any());
    game.scene.add("room-scene", new RoomScene(&game), false, std::any());
    game.scene.add("game-scene", new GameScene(&game), false, std::any());
    game.scene.add("ui-scene", new UIScene(&game), false, std::any());
    game.scene.add("result-scene", new ResultScene(&game), false, std::any());

    game.start();

    return 0;
}
