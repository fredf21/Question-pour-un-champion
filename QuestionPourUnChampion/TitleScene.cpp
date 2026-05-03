/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#include "TitleScene.h"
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

TitleScene::TitleScene(Game* game)
	: Scene(game, SceneSettingsConfig())
{
}

void TitleScene::init(std::any sceneData)
{

}

void TitleScene::preload()
{
	this->load.image("bg", "assets/background.png");
	this->load.font("lovely", "assets/Lovely.otf");
	this->load.image("solo", "assets/titleSceneImg/btn_partie_solo.png");
	this->load.image("reseau", "assets/titleSceneImg/btn_partie_en_reseau.png");
	this->load.image("joindre", "assets/titleSceneImg/btn_joindre.png");
	this->load.image("av_angel", "assets/titleSceneImg/av_angel.png");
	this->load.image("av_panther", "assets/titleSceneImg/av_black_panther.png");
	this->load.image("av_man1", "assets/titleSceneImg/av_man1.png");
	this->load.image("av_man2", "assets/titleSceneImg/av_man2.png");
	this->load.image("av_woman1", "assets/titleSceneImg/av_woman.png");
	this->load.image("av_woman2", "assets/titleSceneImg/av_woman2.png");
	this->load.image("av_ninja", "assets/titleSceneImg/av_ninja.png");
	this->load.audio("qupcSound", "assets/qupcSound.mp3");


}

void TitleScene::create(std::any sceneData)
{
	this->qupcSound = this->sound->addSound("qupcSound", SoundConfig(
		/* mute: */		false,
		/* volume: */	1.f,
		/* rate: */		1.f,
		/* detune: */	0,
		/* seek: */		sf::Time::Zero,
		/* loop: */		true,
		/* delay: */	sf::Time::Zero
	));
	this->qupcSound->play();
	this->createObject();
	this->imgRectangle(this->m_av1Rect, this->m_av1Img, "av1");
	this->imgRectangle(this->m_av2Rect, this->m_av2Img, "av2");
	this->imgRectangle(this->m_av3Rect, this->m_av3Img, "av3");
	this->imgRectangle(this->m_av4Rect, this->m_av4Img, "av4");
	this->imgRectangle(this->m_av5Rect, this->m_av5Img, "av5");
	this->imgRectangle(this->m_av6Rect, this->m_av6Img, "av6");
	this->imgRectangle(this->m_av7Rect, this->m_av7Img, "av7");
	this->imgRectangle(this->m_joinRect, this->m_joinImg);
	this->imgRectangle(this->m_netRect, this->m_netImg);
	this->imgRectangle(this->m_soloRect, this->m_soloImg);
	this->createImgClickEvent();
	this->initialAvatar();

	this->registry->events->on(RegistryEventType::CHANGE_DATA, [this](const Event<RegistryEventType>& event)
		{
			ChangeDataEventData<Game> eventData = event.getDataAs<ChangeDataEventData<Game>>();

			Game* parent = eventData.parent;
			std::string key = eventData.key;

			if (key == "can-connect-key" && this->registry->get<std::string>("gameplay-key") == "host")
			{
				if (this->registry->get<bool>(key)) {
					this->qupcSound->stop();
					this->registry->set(key, false);
					this->scene.start("theme-scene", std::any());
				}
			}
			if (key == "can-connect-key" && this->registry->get<std::string>("gameplay-key") == "join")
			{
				if (this->registry->get<bool>(key)) {
					this->registry->set(key, false);
					this->qupcSound->stop();
					this->scene.start("room-scene", std::any());
				}
			}
		});
}

void TitleScene::update(sf::Time time, sf::Time delta)
{
}

void TitleScene::imgRectangle(RectangleShape*& shape, Image* img, std::string key)
{
	sf::Vector2f topleft = img->bounds.getTopLeft(true);
	shape = this->add.rectangle(topleft.x, topleft.y, img->size.getWidth(), img->size.getHeight(), sf::Color::Transparent);
	shape->origin = { 0.f, 0.f };
	shape->scale = { img->scale.get() };
	shape->depth.setToTop();
	shape->setInteractive(InteractiveConfig());
	if (key != "") {
		this->m_avatarListMap[key] = shape;
	}
}

void TitleScene::createImgClickEvent() 
{
	this->m_joinRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_joinRect->setStrokeStyle(10.f, sf::Color::Red);
		this->m_soloRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_netRect->setStrokeStyle(0.f, sf::Color::Red);
		this->registry->set("gameplay-key", "join");
		this->registry->set("avatar-key", this->m_avatarKey);
		this->scene.run("modal-scene", std::any());
	});

	this->m_netRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_netRect->setStrokeStyle(10.f, sf::Color::Red);
		this->m_joinRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_soloRect->setStrokeStyle(0.f, sf::Color::Red);
		this->registry->set("gameplay-key", "host");
		this->registry->set("avatar-key", this->m_avatarKey);
		this->scene.run("modal-scene", std::any());

	});

	this->m_soloRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_soloRect->setStrokeStyle(10.f, sf::Color::Red);
		this->m_joinRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_netRect->setStrokeStyle(0.f, sf::Color::Red);
		this->qupcSound->stop();
		this->registry->set("gameplay-key", "solo");
		this->registry->set("avatar-key", this->m_avatarKey);
		this->scene.start("theme-scene", std::any());
	});

	this->m_av1Rect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_av1Rect->setStrokeStyle(5.f, sf::Color::Red);
		this->m_av2Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av3Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av4Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av5Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av6Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av7Rect->setStrokeStyle(0.f, sf::Color::Red);
		for (const auto& [key, value] : this->m_avatarListMap)
		{
			if (value == this->m_av1Rect) {
				this->m_avatarKey = key;
			}
		}
	});
	this->m_av2Rect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_av1Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av2Rect->setStrokeStyle(5.f, sf::Color::Red);
		this->m_av3Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av4Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av5Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av6Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av7Rect->setStrokeStyle(0.f, sf::Color::Red);
		for (const auto& [key, value] : this->m_avatarListMap)
		{
			if (value == this->m_av2Rect) {
				this->m_avatarKey = key;
			}
		}

	});
	this->m_av3Rect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_av1Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av2Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av3Rect->setStrokeStyle(5.f, sf::Color::Red);
		this->m_av4Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av5Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av6Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av7Rect->setStrokeStyle(0.f, sf::Color::Red);
		for (const auto& [key, value] : this->m_avatarListMap)
		{
			if (value == this->m_av3Rect) {
				this->m_avatarKey = key;
			}
		}

	});
	this->m_av4Rect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_av1Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av2Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av3Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av4Rect->setStrokeStyle(5.f, sf::Color::Red);
		this->m_av5Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av6Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av7Rect->setStrokeStyle(0.f, sf::Color::Red);
		for (const auto& [key, value] : this->m_avatarListMap)
		{
			if (value == this->m_av4Rect) {
				this->m_avatarKey = key;
			}
		}

	});
	this->m_av5Rect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_av1Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av2Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av3Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av4Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av5Rect->setStrokeStyle(5.f, sf::Color::Red);
		this->m_av6Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av7Rect->setStrokeStyle(0.f, sf::Color::Red);
		for (const auto& [key, value] : this->m_avatarListMap)
		{
			if (value == this->m_av5Rect) {
				this->m_avatarKey = key;
			}
		}

	});
	this->m_av6Rect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_av1Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av2Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av3Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av4Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av5Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av6Rect->setStrokeStyle(5.f, sf::Color::Red);
		this->m_av7Rect->setStrokeStyle(0.f, sf::Color::Red);
		for (const auto& [key, value] : this->m_avatarListMap)
		{
			if (value == this->m_av6Rect) {
				this->m_avatarKey = key;
			}
		}

	});

	this->m_av7Rect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_av1Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av2Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av3Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av4Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av5Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av6Rect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_av7Rect->setStrokeStyle(5.f, sf::Color::Red);
		for (const auto& [key, value] : this->m_avatarListMap)
		{
			if (value == this->m_av7Rect) {
				this->m_avatarKey = key;
			}
		}

	});
}

void TitleScene::createObject()
{
	this->m_bg = this->add.image(0.f, 0.f, "bg");
	this->m_bg->origin = { 0.f, 0.f };
	this->m_bg->displaySize = { 2048.f, 1024.f };

	this->m_soloImg = this->add.image(0.f, 0.f, "solo");
	this->m_soloImg->origin = { 0.f, 0.f };
	this->m_soloImg->displaySize = { 200.f, 50.f };
	this->m_soloImg->position = { (2048 - 200.f) / 2.f , ((1024 - 50.f) / 2.f) - 200.f };

	this->m_netImg = this->add.image(0.f, 0.f, "reseau");
	this->m_netImg->origin = { 0.f, 0.f };
	this->m_netImg->displaySize = { 200.f, 50.f };
	this->m_netImg->position = { (2048 - 200.f) / 2.f , ((1024 - 50.f) / 2.f) - 100.f };

	this->m_joinImg = this->add.image(0.f, 0.f, "joindre");
	this->m_joinImg->origin = { 0.f, 0.f };
	this->m_joinImg->displaySize = { 200.f, 50.f };
	this->m_joinImg->position = { (2048 - 200.f) / 2.f , ((1024 - 50.f) / 2.f) };

	this->avatarTxt = this->add.text((2048 - 15.f) / 2.f, 650.f, "choisissez votre avatar", TextStyleConfig("lovely", 50, FontStyle::Regular, sf::Color::Red));

	this->m_av1Img = this->add.image(320.f, 700.f, "av_angel");
	this->m_av1Img->origin = { 0.f, 0.f };
	this->m_av1Img->displaySize = { 150.f, 150.f };

	this->m_av2Img = this->add.image(520.f, 700.f, "av_panther");
	this->m_av2Img->origin = { 0.f, 0.f };
	this->m_av2Img->displaySize = { 150.f, 150.f };

	this->m_av3Img = this->add.image(720.f, 700.f, "av_man1");
	this->m_av3Img->origin = { 0.f, 0.f };
	this->m_av3Img->displaySize = { 150.f, 150.f };

	this->m_av4Img = this->add.image(920.f, 700.f, "av_man2");
	this->m_av4Img->origin = { 0.f, 0.f };
	this->m_av4Img->displaySize = { 150.f, 150.f };

	this->m_av5Img = this->add.image(1120.f, 700.f, "av_woman1");
	this->m_av5Img->origin = { 0.f, 0.f };
	this->m_av5Img->displaySize = { 150.f, 150.f };

	this->m_av6Img = this->add.image(1320.f, 700.f, "av_woman2");
	this->m_av6Img->origin = { 0.f, 0.f };
	this->m_av6Img->displaySize = { 150.f, 150.f };

	this->m_av7Img = this->add.image(1520.f, 700.f, "av_ninja");
	this->m_av7Img->origin = { 0.f, 0.f };
	this->m_av7Img->displaySize = { 150.f, 150.f };
}

void TitleScene::initialAvatar()
{
	this->m_av1Rect->setStrokeStyle(5.f, sf::Color::Red);
	this->m_av2Rect->setStrokeStyle(0.f, sf::Color::Red);
	this->m_av3Rect->setStrokeStyle(0.f, sf::Color::Red);
	this->m_av4Rect->setStrokeStyle(0.f, sf::Color::Red);
	this->m_av5Rect->setStrokeStyle(0.f, sf::Color::Red);
	this->m_av6Rect->setStrokeStyle(0.f, sf::Color::Red);
	this->m_av7Rect->setStrokeStyle(0.f, sf::Color::Red);
}
