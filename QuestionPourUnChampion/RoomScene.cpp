/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#include "RoomScene.h"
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
#include <stdexcept>
#include "ToUtf8.h"

RoomScene::RoomScene(Game* game)
	: Scene(game, SceneSettingsConfig())
{
}

void RoomScene::init(std::any sceneData)
{

}

void RoomScene::preload()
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
	this->load.image("pret_btn", "assets/roomSceneImg/pret.png");
}

void RoomScene::create(std::any sceneData)
{
	this->registry->set("can-show-retry", false);
	this->registry->set("in-room-scene", true); //in-room-scene
	this->drawRetry();
	this->createInit();
	this->registryEvents();
}

void RoomScene::update(sf::Time time, sf::Time delta)
{
	if (this->m_networkCtx->isInstantiated() && this->m_networkCtx->isConnected()) {
		this->m_networkCtx->poll();
	}

	if (m_connectFuture.valid() && m_connectFuture.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready) {
		this->isConnected = this->m_connectFuture.get();
	}

	if (this->isConnected.has_value()) {
		if (*this->isConnected == false) {
			this->registry->set("can-show-retry", true);
			this->resultText->setFill(sf::Color::Red);
			this->m_retryRect->setFillStyle(sf::Color::Red);
			this->m_retryRect->setInteractive(InteractiveConfig());
			this->m_retryText->setFill(sf::Color::Cyan);

			if (this->registry->get<bool>("can-show-retry")) {
				if (this->m_retryRect!=nullptr) {
					this->m_retryRect->setInteractive(InteractiveConfig());
					this->m_retryRect->alpha = 1.f;
					this->m_retryText->alpha = 1.f;
				}

			}

			this->isConnected = std::nullopt;
		}
		else {
			if (!this->isAlreadyConnected) {
				if (this->resultText) {
					this->resultText->setText("");
					this->resultText->destroy(true);
				}
				this->createObject();
				this->getavatarImg(this->avatarKey, this->m_avatarImg);

			}
			this->isAlreadyConnected = true;
			++this->passageCount;
			if (this->passageCount > 1) {
				this->isAlreadyConnected = false;
			}

		}
		
	}
	if (this->gameplayKey == "host") {
		if (m_startFuture.valid() && m_startFuture.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready) {
			this->isStarted = this->m_startFuture.get();
		}
		if (this->isStarted.has_value()) {
			if (*this->isStarted == true)
				this->m_startServerSide += delta;
			if (this->m_startServerSide >= sf::seconds(0.2)) {
				this->scene.start("game-scene", std::any());
				this->scene.start("ui-scene", std::any());
				this->isStarted = std::nullopt;
				this->isAlreadyConnected = false;
				this->m_startServerSide = sf::seconds(0);
				this->registry->set("in-room-scene", false);
				this->scene.stop("room-scene", std::any());

			}

		}
	}

}

void RoomScene::getavatarImg(std::string avatar, Image* &avatarImg)
{
	if (avatar == "av1") {
		avatarImg = this->add.image(320.f, 200.f, "av_angel");
		avatarImg->origin = { 0.f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av2") {
		avatarImg = this->add.image(320.f, 200.f, "av_panther");
		avatarImg->origin = { 0.f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av3") {
		avatarImg = this->add.image(320.f, 200.f, "av_man1");
		avatarImg->origin = { 0.f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av4") {
		avatarImg = this->add.image(320.f, 200.f, "av_man2");
		avatarImg->origin = { 0.f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av5") {
		avatarImg = this->add.image(320.f, 200.f, "av_woman1");
		avatarImg->origin = { 0.f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av6") {
		avatarImg = this->add.image(320.f, 200.f, "av_woman2");
		avatarImg->origin = { 0.f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}
	else if (avatar == "av7") {
		avatarImg = this->add.image(320.f, 200.f, "av_ninja");
		avatarImg->origin = { 0.f, 0.f };
		avatarImg->displaySize = { 150.f, 150.f };
	}

}

void RoomScene::createObject()
{
	this->m_bg = this->add.image(0.f, 0.f, "bg");
	this->m_bg->origin = { 0.f, 0.f };
	this->m_bg->displaySize = { 2048.f, 1024.f };
	this->m_bg->depth.setToBack();
}

void RoomScene::setNetworkMessage()
{
	if (this->gameplayKey == "host") {
		this->m_networkCtx->setServerOnMessage([this](unsigned int clientId, const std::string& raw, const std::optional<JSONUtils>& json) {
			if (json) {
				const auto& j = *json;
				if (j.contains("avatar_key")) {
					this->opposantAvatar = j["avatar_key"].get<std::string>();
					this->registry->set("opposant-avatar-key", this->opposantAvatar);
					int a = 2;
					this->getavatarImg(this->opposantAvatar, this->m_opposantAvatarImg);
					this->m_opposantAvatarImg->position.setX(1520.f);
					this->m_btnPretImg = this->add.image(1000.f, 512.f, "pret_btn");
					this->m_btnPretImg->scale = { 0.3f, 0.3f };
					this->m_btnPretRect = this->add.rectangle(1000.f, 512.f, this->m_btnPretImg->size.getWidth(), this->m_btnPretImg->size.getHeight(), sf::Color::Transparent);
					this->m_btnPretRect->position = { this->m_btnPretImg->position.getX(), this->m_btnPretImg->position.getY() };
					this->m_btnPretRect->scale = { this->m_btnPretImg->scale.get() };
					this->m_btnPretRect->depth.setToTop();
					this->m_btnPretRect->setInteractive(InteractiveConfig());
					this->m_btnPretRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
						this->m_btnPretRect->disableInteractive();
						GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
						this->m_startFuture = std::async(std::launch::async, [this]() {
							return 	this->m_networkCtx->send(std::string("pret"), this->m_networkCtx->clientId());
						});
					});

				}
			}
			
		});
	}

	else if (this->gameplayKey == "join") {
		this->m_networkCtx->setClientOnMessage([this](const std::string& raw, const std::optional<JSONUtils>& json) {
			if (json) {
				const auto& j = *json;
				if (j.contains("avatar_key")) {
					this->opposantAvatar = j["avatar_key"].get<std::string>();
					this->getavatarImg(this->opposantAvatar, this->m_opposantAvatarImg);
					this->m_opposantAvatarImg->position.setX(1520.f);
					this->registry->set("opposant-avatar-key", this->opposantAvatar);
				}
				if (j.contains("topic")) {
					this->registry->set("quiz-key", j["topic"].get<std::string>());
				}
			}
			if (raw == "pret") {
				this->isAlreadyConnected = false;
				this->scene.start("game-scene", std::any());
				this->scene.start("ui-scene", std::any());
				this->scene.stop("room-scene", std::any());
			}

		});
	}

}

void RoomScene::drawRetry()
{
	this->m_retryRect = this->add.rectangle(1000.f, 512.f, 300, 100, sf::Color::Transparent);
	this->m_retryRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_retryRect->alpha = 0.f;
		this->m_retryRect->disableInteractive();
		this->m_retryText->alpha = 0.f;
		this->registry->set("can-show-retry", false);
		this->scene.run("modal-scene", std::any());

		});
	this->resultText = this->add.text(1024.f, 75.f, makeToUtf8(u8"connexion échouée recommencez"), TextStyleConfig(
		/* fontFamily: */	"lovely",
		/* fontSize: */		40,
		/* fontStyle: */	FontStyle::Regular,
		/* color: */		sf::Color::Transparent
	));
	this->m_retryText = this->add.text(1000.f, 512.f, "Recommencer", TextStyleConfig("lovely", 40, FontStyle::Regular, sf::Color::Transparent));
}

void RoomScene::registryEvents()
{
	this->registry->events->on(RegistryEventType::CHANGE_DATA, [this](const Event<RegistryEventType>& event)
		{
			ChangeDataEventData<Game> eventData = event.getDataAs<ChangeDataEventData<Game>>();

			std::string key = eventData.key;

			if (key == "can-connect-key")
			{
				if (this->registry->get<bool>("can-connect-key")) {
					try {
						std::string  ip = this->registry->get<std::string>("ip_address-key");
						sf::IpAddress addr(ip);
						std::string portString = this->registry->get<std::string>("port-key");
						unsigned int port = static_cast<unsigned int>(std::stoi(portString));
						if (this->gameplayKey == "host") {
							std::string topic = this->registry->get<std::string>("quiz-key");
							this->m_connectFuture = std::async(std::launch::async, [this, addr, port, topic]() {
								return this->m_networkCtx->connect(true, this->avatarKey, addr, port, topic);
								});
						}
						else
							this->m_connectFuture = std::async(std::launch::async, [this, addr, port]() {
							return this->m_networkCtx->connect(false, this->avatarKey, addr, port);
								});
					}
					catch (const std::exception& e) {
						std::cout << "Erreur: " << e.what() << std::endl;
					}
				}
			}
		});
}

void RoomScene::createInit()
{
	// On ne peut pas appeler une scene depuis une autre scene sans passer par un evenement GameObjectEventType::GAMEOBJECT_POINTER_UP
	if (this->registry->has("gameplay-key")) {
		this->gameplayKey = this->registry->get<std::string>("gameplay-key");
	}
	this->passageCount = 0;
	this->m_networkCtx = &NetworkSystemCtx::instance();
	this->setNetworkMessage();
	this->avatarKey = this->registry->get<std::string>("avatar-key");
	//Il faudra copier ip_addr car le regitre grade en memoire l ancienne valeur meme apres l avoir remove 
	// De plus sf::IpAddress prend la reference du string donc le registre devient un int apres et lors de la deuxieme partie
	// vu que le registre devient un int pour remttre un string la dedans souleve une exception si la representation du string
	//n est pas convertible en int
	std::string  ip = this->registry->get<std::string>("ip_address-key");
	sf::IpAddress addr(ip);
	//Meme chose pour le port car stoi prend la reference donc il faut copier pour ne pas corrompre le registre
	std::string portString = this->registry->get<std::string>("port-key");
	unsigned int port = static_cast<unsigned int>(std::stoi(portString));
	std::string topic = "";
	if (this->registry->has("quiz-key"))
		topic = this->registry->get<std::string>("quiz-key");

	if (this->gameplayKey == "host") {
		this->m_connectFuture = std::async(std::launch::async, [this, addr, port, topic]() {
			return  this->m_networkCtx->connect(true, this->avatarKey, addr, port, topic);
			});
	}
	else if (this->gameplayKey == "join")
		this->m_connectFuture = std::async(std::launch::async, [this, addr, port]() {
		return  this->m_networkCtx->connect(false, this->avatarKey, addr, port);
			});
}
