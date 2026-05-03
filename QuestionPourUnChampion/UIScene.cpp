/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#include "UIScene.h"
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

UIScene::UIScene(Game* game)
	: Scene(game, SceneSettingsConfig())
{
}

void UIScene::init(std::any sceneData)
{

}

void UIScene::preload()
{
	this->load.font("lovely", "assets/Lovely.otf");
	this->load.image("av_angel", "assets/titleSceneImg/av_angel.png");
	this->load.image("av_panther", "assets/titleSceneImg/av_black_panther.png");
	this->load.image("av_man1", "assets/titleSceneImg/av_man1.png");
	this->load.image("av_man2", "assets/titleSceneImg/av_man2.png");
	this->load.image("av_woman1", "assets/titleSceneImg/av_woman.png");
	this->load.image("av_woman2", "assets/titleSceneImg/av_woman2.png");
	this->load.image("av_ninja", "assets/titleSceneImg/av_ninja.png");
}

void UIScene::create(std::any sceneData)
{
	this->m_avatarKey = this->registry->get<std::string>("avatar-key");
	this->getavatarImg(this->m_avatarKey, this->m_avatarImg);
	this->add.rectangle(300.f, 650.f, 100.f, 150.f, sf::Color::Blue);
	this->m_scoreText = this->add.text(300.f, 620.f, "0", TextStyleConfig("lovely", 28, FontStyle::Regular, sf::Color::White));
	this->add.text(300.f, 690.f, "POINTS", TextStyleConfig("lovely", 28, FontStyle::Regular, sf::Color::White));
	this->m_timerText = this->add.text(120.f, 40.f, "Temps: 20", TextStyleConfig("lovely", 28, FontStyle::Regular, sf::Color::White));
	const std::string gameplay = this->registry->get<std::string>("gameplay-key");
	this->m_gameMode = gameplay == "host" || gameplay == "join" ? M_GAMEMODE::NETWORKING : M_GAMEMODE::SOLO;
	if (m_gameMode == M_GAMEMODE::NETWORKING) {
		this->m_opposantAvatarKey = this->registry->get<std::string>("opposant-avatar-key");
		this->getavatarImg(this->m_opposantAvatarKey, this->m_opposantAvatarImg);
		this->m_opposantAvatarImg->position.setX(1728.f);
		this->add.rectangle(1728.f, 650.f, 100.f, 150.f, sf::Color(160, 160, 160));
		this->m_opposantScoreText = this->add.text(1728.f, 620.f, "0", TextStyleConfig("lovely", 28, FontStyle::Regular, sf::Color::White));
		this->add.text(1728.f, 690.f, "POINTS", TextStyleConfig("lovely", 28, FontStyle::Regular, sf::Color::White));
	}
	else {
		
		if (this->m_timerText) {
			this->m_timerText->position = {120.f, 40.f};
		}
	}
	this->registry->events->on(RegistryEventType::CHANGE_DATA, [this](const Event<RegistryEventType>& event) {
		ChangeDataEventData<Game> eventData = event.getDataAs<ChangeDataEventData<Game>>();

		Game* parent = eventData.parent;
		std::string key = eventData.key;

		if (key == "ui-temps")
		{
			if (this->m_timerText) this->m_timerText->setText(this->registry->get<std::string>("ui-temps"));
		}
		if (key == "ui-score")
		{
			if (this->m_scoreText) this->m_scoreText->setText(this->registry->get<std::string>("ui-score"));
		}
		if (key == "ui-opposant-score")
		{
			if (this->m_opposantScoreText) this->m_opposantScoreText->setText(this->registry->get<std::string>("ui-opposant-score"));

		}
		// Ajouter pour le solo ici
	});
}

void UIScene::update(sf::Time time, sf::Time delta)
{

}

void UIScene::getavatarImg(std::string avatar, Image*& avatarImg)
{
	if (avatar == "av1") {
		avatarImg = this->add.image(300.f, 425.f, "av_angel");
		avatarImg->origin = { 0.5f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av2") {
		avatarImg = this->add.image(300.f, 425.f, "av_panther");
		avatarImg->origin = { 0.5f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av3") {
		avatarImg = this->add.image(300.f, 425.f, "av_man1");
		avatarImg->origin = { 0.5f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av4") {
		avatarImg = this->add.image(300.f, 425.f, "av_man2");
		avatarImg->origin = { 0.5f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av5") {
		avatarImg = this->add.image(300.f, 425.f, "av_woman1");
		avatarImg->origin = { 0.5f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av6") {
		avatarImg = this->add.image(300.f, 425.f, "av_woman2");
		avatarImg->origin = { 0.5f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av7") {
		avatarImg = this->add.image(300.f, 425.f, "av_ninja");
		avatarImg->origin = { 0.5f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
}
