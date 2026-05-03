/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#include "ResultScene.h"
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
#include "ToUtf8.h"
#include <future>

ResultScene::ResultScene(Game* game)
	: Scene(game, SceneSettingsConfig())
{
}

void ResultScene::init(std::any sceneData)
{

}

void ResultScene::preload()
{
	this->load.font("lovely", "assets/Lovely.otf");
	this->load.image("rejouerBtn", "assets/resultSceneImg/rejouer.png");
	this->load.image("quitBtn", "assets/resultSceneImg/quitter.png");
	this->load.audio("winSound", "assets/winSound.mp3");
	this->load.audio("loseSound", "assets/loseSound.mp3");
}

void ResultScene::create(std::any sceneData)
{
	this->winSound = this->sound->addSound("winSound", SoundConfig(
		/* mute: */		false,
		/* volume: */	1.f,
		/* rate: */		1.f,
		/* detune: */	0,
		/* seek: */		sf::Time::Zero,
		/* loop: */		false,
		/* delay: */	sf::Time::Zero
	));
	this->loseSound = this->sound->addSound("loseSound", SoundConfig(
		/* mute: */		false,
		/* volume: */	1.f,
		/* rate: */		1.f,
		/* detune: */	0,
		/* seek: */		sf::Time::Zero,
		/* loop: */		false,
		/* delay: */	sf::Time::Zero
	));
	const std::string gameplay = this->registry->get<std::string>("gameplay-key");
	this->m_gameMode = gameplay == "host" || gameplay == "join" ? M_GAMEMODE::NETWORKING : M_GAMEMODE::SOLO;
	this->resultText = this->add.text(1024.f, 100.f, "RESULTATS", TextStyleConfig("lovely", 40, FontStyle::Regular, sf::Color::White));
	this->winText = this->add.text(1024.f, 200.f, "", TextStyleConfig("lovely", 40, FontStyle::Regular, sf::Color::White));
	if (this->registry->has("winner")) this->m_winkey = this->registry->get<bool>("winner");
	if (this->registry->has("equality")) this->m_equalkey = this->registry->get<bool>("equality");
	if (this->m_winkey.has_value()) {
		if (*this->m_winkey) {
			this->winSound->play();
			this->winText->setText(makeToUtf8("TU AS GAGNÉ"));
			if (this->m_gameMode == M_GAMEMODE::NETWORKING) {
				this->networkGameplay();
			}
			else {
				this->soloGameplay();
			}
		}
		else {
			this->loseSound->play();
			this->winText->setText(makeToUtf8("TU AS PERDU"));
			if (this->m_gameMode == M_GAMEMODE::NETWORKING) {
				this->networkGameplay();
			}
			else {
				this->soloGameplay();
			}
		}
	}
	if (this->m_equalkey.has_value()) {
		this->winText->setText(makeToUtf8("SCORE À ÉGALITÉ"));
		if (this->m_gameMode == M_GAMEMODE::NETWORKING) {
			this->networkGameplay();
		}
		else {
			this->soloGameplay();
		}
	}
	Image* rejouerImg = this->add.image(256.f, 768.f, "rejouerBtn");
	rejouerImg->scale = { 0.3f, 0.3f };
	RectangleShape* rejouerRect = this->add.rectangle(256.f, 768.f, rejouerImg->size.getWidth(), rejouerImg->size.getHeight(), sf::Color::Transparent);
	rejouerRect->scale = { 0.3f, 0.3f };
	rejouerRect->setInteractive(InteractiveConfig());
	rejouerRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this, rejouerRect](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		if (this->m_gameMode == M_GAMEMODE::NETWORKING) {
			if (this->m_networkCtx->isHosting()) {
				this->m_networkCtx->send(std::string("rejouer"));
				std::future<bool> rejouerfuture = std::async(std::launch::async, [this]() {
					return this->m_networkCtx->send(std::string("time_receive"));
				});
				while (!rejouerfuture.valid() &&
					rejouerfuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready) {
				}
				this->m_networkCtx->setServerOnMessage([this](unsigned int clientId, const std::string& raw, const std::optional<JSONUtils>& json) {
					if (raw == "ok") {
						if (this->registry->has("winner"))
							this->registry->remove("winner");

						if (this->registry->has("score"))
							this->registry->set("score", 0);

						if (this->registry->has("opposant_score"))
							this->registry->set("opposant_score", 0);

						if (this->registry->has("equality"))
							this->registry->remove("equality");

						this->winText->setText("");
						this->resultText->setText("");
						this->scene.start("game-scene", std::any());
						this->scene.start("ui-scene", std::any());
						this->scene.stop("result-scene", std::any());

					}
				});
			}
		}
		else {
			this->scene.start("game-scene", std::any());
			this->scene.start("ui-scene", std::any());
		}
		});

	Image* quitterImg = this->add.image(1792.f, 768.f, "quitBtn");
	quitterImg->scale = { 0.3f, 0.3f };
	RectangleShape* quitRect = this->add.rectangle(1792.f, 768.f, quitterImg->size.getWidth(), quitterImg->size.getHeight(), sf::Color::Transparent);
	quitRect->scale = { 0.3f, 0.3f };


	quitRect->setInteractive(InteractiveConfig());
	quitRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		if (this->registry->has("gameplay-key"))
			this->registry->remove("gameplay-key");

		if (this->registry->has("avatar-key"))
			this->registry->remove("avatar-key");

		if (this->registry->has("ip_address-key"))
			this->registry->remove("ip_address-key");

		if (this->registry->has("port-key"))
			this->registry->remove("port-key");

		if (this->registry->has("quiz-key"))
			this->registry->remove("quiz-key");

		if (this->registry->has("opposant-avatar-key"))
			this->registry->remove("opposant-avatar-key");

		if (this->registry->has("winner"))
			this->registry->remove("winner");

		if (this->registry->has("score"))
			this->registry->remove("score");

		if (this->registry->has("opposant_score"))
			this->registry->remove("opposant_score");

		if (this->registry->has("equality"))
			this->registry->remove("equality");
		if (this->m_networkCtx)
			this->m_networkCtx->shutdown();
		this->winText->setText("");
		this->resultText->setText("");
		this->scene.start("title-scene", std::any());

	});
	if (this->m_gameMode == M_GAMEMODE::NETWORKING && !this->m_networkCtx->isHosting()) {
		quitRect->position.setX(1024.f);
		quitterImg->position.setX(1024.f);
		rejouerImg->alpha = 0.f;
		rejouerRect->disableInteractive();
		rejouerRect->alpha = 0.f;

	}
}

void ResultScene::update(sf::Time time, sf::Time delta)
{
	if (this->m_gameMode == M_GAMEMODE::NETWORKING) {
		this->m_networkCtx->poll();
	}
}

void ResultScene::networkGameplay()
{
	this->m_networkCtx = &NetworkSystemCtx::instance();
	if (this->m_networkCtx->isClient()) {
		int a = 2;
		this->m_networkCtx->setClientOnMessage([this](const std::string& raw, const std::optional<JSONUtils>& json) {
			if (raw == "rejouer") {
				if (this->registry->has("score")) {
					unsigned int score = 0;
					this->registry->set("score", score);
				}

				if (this->registry->has("opposant_score")) {
					unsigned int op_score = 0;

					this->registry->set("opposant_score", op_score);

				}

				if (this->registry->has("winner"))
					this->registry->remove("winner");

				if (this->registry->has("equality"))
					this->registry->remove("equality");

				this->scene.start("game-scene", std::any());
				this->scene.start("ui-scene", std::any());
				this->scene.stop("result-scene", std::any());
			}
			this->m_networkCtx->send(std::string("ok"));

			});
	}
	this->add.rectangle(256.f, 512.f, 300, 300, sf::Color::Blue);
	Text* first_gamerText1 = this->add.text(256.f, 512.f, "", TextStyleConfig("lovely", 40, FontStyle::Regular, sf::Color::White));
	Text* first_gamerText2 = this->add.text(256.f, 570.f, "", TextStyleConfig("lovely", 40, FontStyle::Regular, sf::Color::White));

	this->add.rectangle(1792.f, 512.f, 300, 300, sf::Color::Blue);
	Text* second_gamerText1 = this->add.text(1792.f, 512.f, "", TextStyleConfig("lovely", 40, FontStyle::Regular, sf::Color::White));
	Text* second_gamerText2 = this->add.text(1792.f, 570.f, "", TextStyleConfig("lovely", 40, FontStyle::Regular, sf::Color::White));
	if (this->m_networkCtx->isHosting()) {
		first_gamerText1->setText("VOUS");
		first_gamerText2->setText(std::to_string(this->registry->get<unsigned int>("score")) + " POINTS");
		second_gamerText1->setText("JOUEUR 2");
		second_gamerText2->setText(std::to_string(this->registry->get<unsigned int>("opposant_score")) + " POINTS");
	}
	else {
		first_gamerText1->setText("JOUEUR 1");
		first_gamerText2->setText(std::to_string(this->registry->get<unsigned int>("opposant_score")) + " POINTS");
		second_gamerText1->setText("VOUS");
		second_gamerText2->setText(std::to_string(this->registry->get<unsigned int>("score")) + " POINTS");
	}
}

void ResultScene::soloGameplay()
{
	// Récupération des données du mode solo
	int score = 0;
	int minScore = 0;

	if (this->registry->has("score")) {
		score = this->registry->get<unsigned int>("score");
	}

	if (this->registry->has("minScore")) {
		minScore = this->registry->get<int>("minScore");
	}
	else {
		minScore = 50;
	}

	const std::string scoreText = "SCORE FINAL : " + std::to_string(score) + " / " + std::to_string(minScore);
	this->add.text(1024.f, 350.f, scoreText, TextStyleConfig("lovely", 36, FontStyle::Regular, sf::Color::White));

	const bool isWin = (score >= minScore);
	if (isWin) {
		this->add.text(
			1024.f,
			450.f,
			makeToUtf8("BRAVO ! TU AS RÉUSSI LE QUIZ"),
			TextStyleConfig("lovely", 32, FontStyle::Regular, sf::Color::Green)
		);
	}
	else {
		this->add.text(
			1024.f,
			450.f,
			makeToUtf8("DOMMAGE, TU N'AS PAS ATTEINT LE SCORE MINIMUM"),
			TextStyleConfig("lovely", 32, FontStyle::Regular, sf::Color::Red)
		);
	}
}
