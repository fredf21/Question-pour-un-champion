/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#include "LoadingScene.h"
#include "SceneSettingsConfig.h"
#include "TweenConfig.h"
#include "MathUtils.h"
#include "Easing.h"
#include "Interpolation.h"
#include "AnimationManager.h"
#include "RectangleHitArea.h"
#include "CircleHitArea.h"
#include "PolygonHitArea.h"
#include "BaseSoundManager.h"
#include "DataManager.h"
#include "ScaleManager.h"
#include "ColorUtils.h"
#include "ToUtf8.h"
LoadingScene::LoadingScene(Game* game)
	: Scene(game, SceneSettingsConfig())
{
}

void LoadingScene::init(std::any sceneData)
{

}

void LoadingScene::preload()
{
	this->load.font("lovely", "assets/Lovely1.otf");

}

void LoadingScene::create(std::any sceneData)
{
	this->loadingtBar2 = this->add.rectangle(512.f, 75.f, 1024, 70.f, sf::Color::White);
	this->loadingtBar2->origin = { 0, 0.5f };
	this->loadingtBar = this->add.rectangle(512.f, 75.f, 1024, 70.f, sf::Color::Green);
	this->loadingtBar->origin = { 0, 0.5f };
	this->loadingText = this->add.text(1024.f, 75.f, "MERCI DE PATIENTER LE LLM CHARGE LES QUESTIONS...", TextStyleConfig(
		/* fontFamily: */	"lovely",
		/* fontSize: */		40,
		/* fontStyle: */	FontStyle::Regular,
		/* color: */		sf::Color::Red
	));
	this->timerEvent = this->time.addEvent(TimerEventConfig(
						/* delay: */		sf::milliseconds(4000),
						/* callback: */		nullptr,
						/* repeatCount: */	0,
						/* loop: */			true,
						/* timeScale: */	1.f,
						/* startAt: */		sf::Time::Zero,
						/* paused: */		false
					));
}

void LoadingScene::update(sf::Time time, sf::Time delta)
{
	this->loadingtBar->setSize(1034 * this->timerEvent->getProgress(), 70.f);
}
