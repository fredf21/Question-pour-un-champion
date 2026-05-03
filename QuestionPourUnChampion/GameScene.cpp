/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#include "GameScene.h"
#include "EventDataPointer.h"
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

GameScene::GameScene(Game* game)
	: Scene(game, SceneSettingsConfig()), m_buzzButton{ nullptr }
{
}

void GameScene::init(std::any sceneData)
{
}

void GameScene::preload()
{
	this->load.font("lovely","assets/Lovely.otf");
	this->load.audio("buzzsound", "assets/buzzsound.mp3");
	this->load.audio("timerSound", "assets/timerSound.mp3");
	this->load.audio("good_answerSound", "assets/good_answerSound.mp3");
	this->load.audio("bad_answerSound", "assets/bad_answerSound.mp3");
	this->load.image("av_angel", "assets/titleSceneImg/av_angel.png");
	this->load.image("av_panther", "assets/titleSceneImg/av_black_panther.png");
	this->load.image("av_man1", "assets/titleSceneImg/av_man1.png");
	this->load.image("av_man2", "assets/titleSceneImg/av_man2.png");
	this->load.image("av_woman1", "assets/titleSceneImg/av_woman.png");
	this->load.image("av_woman2", "assets/titleSceneImg/av_woman2.png");
	this->load.image("av_ninja", "assets/titleSceneImg/av_ninja.png");
}

void GameScene::create(std::any sceneData)
{
	this->registry->set("ui-score", "0");
	this->registry->set("ui-temps", "temps : 0");
	while (!this->m_questionQueue.empty()) this->m_questionQueue.pop();
	this->m_avatarKey = this->registry->get<std::string>("avatar-key");
	this->buzzSound = this->sound->addSound("buzzsound", SoundConfig(
		/* mute: */		false,
		/* volume: */	1.f,
		/* rate: */		1.f,
		/* detune: */	0,
		/* seek: */		sf::Time::Zero,
		/* loop: */		false,
		/* delay: */	sf::Time::Zero
	));
	this->bad_answerSound = this->sound->addSound("bad_answerSound", SoundConfig(
		/* mute: */		false,
		/* volume: */	1.f,
		/* rate: */		1.f,
		/* detune: */	0,
		/* seek: */		sf::Time::Zero,
		/* loop: */		false,
		/* delay: */	sf::Time::Zero
	));
	this->good_answerSound = this->sound->addSound("good_answerSound", SoundConfig(
		/* mute: */		false,
		/* volume: */	1.f,
		/* rate: */		1.f,
		/* detune: */	0,
		/* seek: */		sf::Time::Zero,
		/* loop: */		false,
		/* delay: */	sf::Time::Zero
	));
	this->timerSound = this->sound->addSound("timerSound", SoundConfig(
		/* mute: */		false,
		/* volume: */	1.f,
		/* rate: */		1.f,
		/* detune: */	0,
		/* seek: */		sf::Time::Zero,
		/* loop: */		false,
		/* delay: */	sf::Time::Zero
	));
	const std::string questionsFile = this->registry->get<std::string>(std::string("quiz-key"));
	const std::string gameplay = this->registry->get<std::string>("gameplay-key");

	this->m_buzzQuiz = new BuzzQuiz(questionsFile);
	this->m_gameMode = gameplay == "host" || gameplay == "join" ? M_GAMEMODE::NETWORKING : M_GAMEMODE::SOLO;
	if (m_gameMode == M_GAMEMODE::NETWORKING) {
		this->m_opposantAvatarKey = this->registry->get<std::string>("opposant-avatar-key");
		this->networkGameplay();
		this->createAnswerButton();
		this->createAnswerText();
		std::vector<Question> questions = this->m_buzzQuiz->questions();
		Question q = questions[0];
		this->affectTextToAnswerButton(q);
	}

	if (m_gameMode == M_GAMEMODE::SOLO) {
		this->soloGameplay();
	}
}

void GameScene::update(sf::Time time, sf::Time delta)
{
	if (this->m_gameMode ==  M_GAMEMODE::NETWORKING) {
		this->m_networkCtx->poll();
		if (this->m_networkCtx->isHosting()) {
			if (this->questionTimerStarted) {
				this->elapsedTime = this->elapsedTime + delta;
				if (this->elapsedTime >= sf::seconds(1))
				{
					this->scoringTime -= sf::seconds(1);
					this->elapsedTime = sf::Time::Zero;
					this->registry->set("ui-temps", "Temps: " + std::to_string(static_cast<int>(this->scoringTime.asSeconds())));
					JSONUtils j; j["time"] = static_cast<int>(this->scoringTime.asSeconds());
					std::string s = j.dump();
					this->m_networkCtx->send(s);
					this->questionTimerStarted = false;
					if (this->scoringTime <= sf::Time::Zero) {
						this->questionTimerStarted = false;
						this->scoringTime = sf::seconds(20);
						if (this->m_buzzQuiz->nextQuestion()) {
							this->m_buzzButton->setInteractive(InteractiveConfig());
							this->changeBuzzButtonColor(false);
							this->avoid_timer = false;
							this->time.removeAllEvents();
							std::future<bool> m_sendNexQuestionFuture = std::async(std::launch::async, [this]() {
								return 	this->m_networkCtx->send(std::string("next_question"));
								});
							this->m_questionQueue.pop();
							Question q = this->m_questionQueue.front();
							this->m_questionText->setText(makeToUtf8(q.question));
							this->affectTextToAnswerButton(q);
						}
						else {
							if (this->m_score > this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId())) {
								std::future<bool> resultFuture = std::async(std::launch::async, [this]() {
									return 	this->m_networkCtx->send(std::string("you_lose"));
								});
								this->registry->set("winner", true);
								this->registry->set("score", this->m_score);
								this->registry->set("opposant_score",
								this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId()));
								this->m_score = 0;
								this->scene.stop("ui-scene", std::any());
								this->scene.start("result-scene", std::any());
								this->scene.stop("game-scene", std::any());
							}
							else if (this->m_score < this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId())) {
								std::future<bool> resultFuture = std::async(std::launch::async, [this]() {
									return 	this->m_networkCtx->send(std::string("you_win"));
									});
								this->registry->set("winner", false);
								this->registry->set("score", this->m_score);
								this->registry->set("opposant_score",
									this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId()));
								this->m_score = 0;
								this->scene.stop("ui-scene", std::any());
								this->scene.start("result-scene", std::any());
								this->scene.stop("game-scene", std::any());
							}
							else {
								std::future<bool> resultFuture = std::async(std::launch::async, [this]() {
									return 	this->m_networkCtx->send(std::string("equal_score"));
									});
								this->registry->set("equality", true);
								this->registry->set("score", this->m_score);
								this->registry->set("opposant_score",
									this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId()));
								this->m_score = 0;
								this->scene.stop("ui-scene", std::any());
								this->scene.start("result-scene", std::any());
								this->scene.stop("game-scene", std::any());
							}
						}
					}
				}
			}

		}
	}


	if (this->m_gameMode == M_GAMEMODE::SOLO && this->questionTimerStarted) {
		if (this->m_currentQuestionIndex >= static_cast<int>(this->m_questions.size())) {
			this->questionTimerStarted = false;
			return;
		}

		const sf::Time currentElapsed = time - this->questionStartTime;
		const sf::Time remainingTime = this->questionTimeLimit - currentElapsed;
		const int secondsLeft = static_cast<int>(remainingTime > sf::Time::Zero ? remainingTime.asSeconds() : 0.f);
		this->registry->set("ui-temps", "Temps: " + std::to_string(secondsLeft));

		if (!this->m_hasBuzzed && currentElapsed >= this->questionTimeLimit) {
			if (this->m_resultText) this->m_resultText->setText(makeToUtf8(u8"Temps ecoulé !"));
			this->advanceSoloQuestion();
			return;
		}

		if (this->m_hasBuzzed) {
			const sf::Time answerElapsed = time - this->timeSinceBuzz;
			if (answerElapsed >= this->answerTimeLimit) {
				if (this->m_resultText) this->m_resultText->setText(makeToUtf8(u8"Temps de reponse ecoulé !"));
				this->advanceSoloQuestion();
				return;
			}
		}
	}
}

void GameScene::networkGameplay()
{
	this->m_networkCtx = &NetworkSystemCtx::instance();
	this->changeAnswerButtonColor = [this](const bool canAnswer) {
		if (canAnswer) {
			for (size_t i = 0; i < 4; ++i) {
				this->m_responseButton[i]->setFillStyle(sf::Color::Blue);
			}

		}
		else {
			for (size_t i = 0; i < 4; ++i) {
				this->m_responseButton[i]->setFillStyle(sf::Color(160, 160, 160));
			}
		}

	};//this->changeBuzzButtonColor(true);
	this->changeBuzzButtonColor = [this](const bool isbuzzed) {
		if (isbuzzed) {
			this->m_buzzButton->setFillStyle(sf::Color(160, 160, 160));
		}
		else {
			this->m_buzzButton->setFillStyle(sf::Color::Blue);
		}
	};
	this->m_buzzButton = this->add.rectangle(1024.f, 750.f, 500.f, 100.f, sf::Color::Blue);
	this->m_buzzButton->setInteractive(InteractiveConfig());
	this->m_buzzText = this->add.text(1024.f, 750.f, "BUZZ", TextStyleConfig("lovely", 28, FontStyle::Regular, sf::Color::White));

	this->m_topicText = this->add.text(1024.f, 100.f, "", TextStyleConfig("lovely", 40, FontStyle::Regular, sf::Color::White));
	this->m_questionText = this->add.text(1024.f, 200.f, "", TextStyleConfig("lovely", 30, FontStyle::Regular, sf::Color::White));
	this->m_questions = this->m_buzzQuiz->questions();
	this->registry->set("score", 0);
	this->registry->set("opposant_score", 0);
	this->registry->set("ui-opposant-score", "0");
	for (size_t i = 0; i < m_questions.size(); ++i) {
		this->m_questionQueue.push(this->m_questions[i]);
	}
	if (this->m_networkCtx->isHosting()) {

		this->m_topicText->setText(makeToUtf8(this->m_buzzQuiz->topic()));
		this->m_questionText->setText(makeToUtf8(this->m_questionQueue.front().question));
		/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		///											Buzz du serveur																		 ////
		/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		/**/this->m_buzzButton->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event)  //////
		/**/	{																														/////
		/**/			GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();//////////////////////
		/**/			this->buzzSound->play();																	   //////////////////////
		/**/			this->m_buzzQuiz->addBuzz(this->m_PlayerId);												   //////////////////////
		/**/			this->m_buzzQuiz->onPlayerBuzzed(this->m_PlayerId);											   //////////////////////
		/**/	});//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		///definition de l appel de la fonction si un player buzz le but de le definir dans la partie du serveur est que c est lui//////////////
		///qui orchestre le jeu le client envoie juste des donnees et en fonction de la donnee envoyer on appel le callback correspondant///////
		/// au niveau du serveur																										////////
		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		/**/	this->m_buzzQuiz->onPlayerAnswer = [this](PlayerId p_id, int answerId) {										    ////////////
		/**/		bool answer = this->m_buzzQuiz->answerToQuestion(p_id, answerId, this->hasNextQuestion);						////////////
		/**/		this->timerSound->pause();																						////////////
		/**/		if (p_id == this->m_PlayerId) {																					////////////
		/**/			this->avoid_timer = true;																					////////////
		/**/			this->answerChecker = false;																				////////////
		/**/			if (answer) {																								////////////
		/**/				this->good_answerSound->play();																			////////////
		/**/				//On arrete le timer																					////////////
		/**/				this->questionTimerStarted = false;																		////////////
		/**/				this->m_networkCtx->send(std::string("stop_timer"));													////////////
		/**/																														////////////
		/**/				//On calcule les points																					////////////
		/**/				int points = static_cast<int>(this->scoringTime.asSeconds());											////////////
		/**/				this->m_score = this->m_buzzQuiz->calculateScore(this->m_PlayerId, points);								////////////
		/**/				this->registry->set("ui-score", std::to_string(this->m_score));											////////////
		/**/				std::future<bool> scoreFuture = std::async(std::launch::async, [this]() {								////////////
		/**/					JSONUtils j; j["update_opposant_score"] = this->m_score;											////////////
		/**/					return this->m_networkCtx->send(j.dump());															////////////
		/**/				});																										////////////
		/**/				this->timerSound->stop();																				////////////
		/**/																														////////////
		/**/				while(!scoreFuture.valid() &&																			////////////
		/**/						scoreFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}				////////////
		/**/				if (hasNextQuestion) {																					////////////
		/**/					this->m_buzzButton->setInteractive(InteractiveConfig());											////////////
		/**/					this->changeBuzzButtonColor(false);																	////////////
		/**/					this->avoid_timer = false;																			////////////
		/**/					this->time.removeAllEvents();																		////////////
		/**/					//Le quiz constient une question suivante donc on enleve l'ancienne question dans la queue			////////////
		/**/					this->m_questionQueue.pop();																		////////////
		/**/																														////////////
		/**/					//Pour des soucis d'egalite de chance dans l affichage des question on envoie d'abord la commande   ////////////
		/**/					//next_question au client pour qu il mette son UI a jour avant l'affichage de la question suivante  ////////////
		/**/					std::future<bool> nextQuestFuture = std::async(std::launch::async, [this]() {						////////////
		/**/					return this->m_networkCtx->send(std::string("next_question"));										////////////
		/**/					});																									////////////
		/**/					while(!nextQuestFuture.valid() &&																	////////////
		/**/						nextQuestFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}			////////////
		/**/					//On affiche la question suivante																	////////////
		/**/					Question q = this->m_questionQueue.front();															////////////
		/**/					this->m_questionText->setText(makeToUtf8(q.question));												////////////
		/**/					this->affectTextToAnswerButton(q);																	////////////
		/**/				}																										////////////
		/**/				else{																									////////////
		/**/					if(this->m_score > this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId())) {				////////////
		/**/																														////////////
		/**/						std::future<bool> resFuture = std::async(std::launch::async, [this]() {							////////////
		/**/							return this->m_networkCtx->send(std::string("you_lose"));									////////////
		/**/						});																								////////////
		/**/						while(!resFuture.valid() &&																		////////////
		/**/						resFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}				////////////
		/**/						this->registry->set("winner", true);															////////////
		/**/						this->registry->set("score", this->m_score);													////////////
		/**/						this->registry->set("opposant_score",															////////////
		/**/							this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId()));							////////////	
		/**/						this->m_score = 0;																				////////////
		/**/					}																									////////////
		/**/					else if(this->m_score < this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId())){			////////////
		/**/						std::future<bool> resFuture = std::async(std::launch::async, [this]() {							////////////
		/**/							return this->m_networkCtx->send(std::string("you_win"));									////////////
		/**/						});																								////////////
		/**/						while(!resFuture.valid() &&																		////////////
		/**/						resFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}				////////////
		/**/						this->registry->set("winner", false);															////////////
		/**/						this->registry->set("score", this->m_score);													////////////
		/**/						this->registry->set("opposant_score",															////////////
		/**/							this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId()));							////////////
		/**/						this->m_score = 0;																				////////////
		/**/																														////////////
		/**/					}																									////////////
		/**/					else {																								////////////
		/**/						std::future<bool> resFuture = std::async(std::launch::async, [this]() {							////////////
		/**/							return this->m_networkCtx->send(std::string("equal_score"));								////////////
		/**/						});																								////////////
		/**/						while(!resFuture.valid() &&																		////////////
		/**/						resFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}				////////////
		/**/						this->registry->set("equality", true);															////////////
		/**/						this->registry->set("score", this->m_score);													////////////
		/**/						this->registry->set("opposant_score",															////////////
		/**/							this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId()));							////////////
		/**/						this->m_score = 0;																				////////////
		/**/					}																									////////////
		/**/					this->scene.stop("ui-scene", std::any());															////////////
		/**/					this->scene.start("result-scene", std::any());														////////////
		/**/																														////////////
		/**/				}																										////////////
		/**/			}																											////////////
		/**/			else {																								        ////////////
		/**/				this->timerSound->resume();																				////////////
		/**/				this->bad_answerSound->play();																			////////////
		/**/				this->changeBuzzButtonColor(true);																	    ////////////
		/**/				this->m_buzzButton->disableInteractive(); // on desactive le bouton										////////////
		/**/																														////////////
		/**/				this->m_networkCtx->send(std::string("can_buzz"));														////////////
		/**/				this->time.addEvent(TimerEventConfig(																	////////////
		/**/					/* delay: */		sf::seconds(3),																	////////////
		/**/					/* callback: */		[this]() {																		////////////
		/**/											this->m_buzzButton->setInteractive(InteractiveConfig());					////////////
		/**/											this->changeBuzzButtonColor(false);											////////////
		/**/					},																									////////////
		/**/					/* repeatCount: */	0,																				////////////
		/**/					/* loop: */			false,																			////////////
		/**/					/* timeScale: */	1.f,																			////////////
		/**/					/* startAt: */		sf::Time::Zero,																	////////////
		/**/					/* paused: */		false																			////////////
		/**/			));// le reactiver apres 3s si la reponse est bonne pour passer a la question suivante//////////////////////////////////
		/**/			}																											////////////
		/**/																														////////////
		/**/																														////////////
		/**/			}																											////////////
		/**/			else {																										////////////
		/**/				if (answer) {																							////////////
		/**/					this->timerSound->stop();																			////////////
		/**/					std::future<bool> updateTimerFuture = std::async(std::launch::async, [this]() {						////////////
		/**/						return this->m_networkCtx->send(std::string("stop_timer"));										////////////
		/**/					});																									////////////
		/**/					while(!updateTimerFuture.valid() &&																	////////////
		/**/						updateTimerFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}		////////////
		/**/					this->avoid_timer = true;																			////////////
		/**/					this->answerChecker = false;																		////////////
		/**/					//On calcule les points																				////////////
		/**/					int points = static_cast<int>(this->scoringTime.asSeconds());										////////////
		/**/					this->m_buzzQuiz->calculateScore(this->m_networkCtx->clientId(), points);							////////////
		/**/					this->registry->set("ui-opposant-score",std::to_string(this->m_buzzQuiz->							////////////
		/**/						getPlayerScore(this->m_networkCtx->clientId())));												////////////
		/**/					std::future<bool> updateFuture = std::async(std::launch::async, [this]() {							////////////
		/**/						JSONUtils json;																					////////////
		/**/						json["update_score"] = this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId());		////////////
		/**/						return this->m_networkCtx->send(json.dump());													////////////
		/**/					});																									////////////
		/**/					while(!updateFuture.valid() &&																		////////////
		/**/						updateFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}				////////////
		/**/					if (this->hasNextQuestion) {																		////////////
		/**/						this->time.removeAllEvents();																	////////////
		/**/					std::future<bool> nextQuestFuture = std::async(std::launch::async, [this]() {						////////////
		/**/					return this->m_networkCtx->send(std::string("next_question"));										////////////
		/**/					});																									////////////
		/**/					while(!nextQuestFuture.valid() &&																	////////////
		/**/					nextQuestFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}				////////////	
		/**/					this->m_buzzButton->setInteractive(InteractiveConfig());											////////////
		/**/					this->changeBuzzButtonColor(false);																	////////////
		/**/					this->avoid_timer = false;																			////////////
		/**/					//Le quiz constient une question suivante donc on enleve l'ancienne question dans la queue			////////////
		/**/					this->m_questionQueue.pop();																		////////////
		/**/					Question q = this->m_questionQueue.front();															////////////
		/**/					this->m_questionText->setText(makeToUtf8(q.question));												////////////
		/**/					this->affectTextToAnswerButton(q);																	////////////
		/**/					}																									////////////
		/**/					else {																								////////////
		/**/						if(this->m_score > this->m_buzzQuiz->getPlayerScore(p_id)){										////////////
		/**/							std::future<bool> winFuture = std::async(std::launch::async, [this]() {						////////////
		/**/								return this->m_networkCtx->send(std::string("you_lose"));								////////////
		/**/							});																							////////////
		/**/							while(!winFuture.valid() &&																	////////////
		/**/							winFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}			////////////
		/**/							this->registry->set("winner", true);														////////////
		/**/							this->registry->set("score", this->m_score);												////////////
		/**/							this->registry->set("opposant_score",														////////////
		/**/							this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId()));							////////////
		/**/							this->m_score = 0;																			////////////
		/**/						}																								////////////
		/**/						else if (this->m_score < this->m_buzzQuiz->getPlayerScore(p_id)) {								////////////
		/**/							std::future<bool> winFuture = std::async(std::launch::async, [this]() {						////////////
		/**/								return this->m_networkCtx->send(std::string("you_win"));								////////////
		/**/							});																							////////////
		/**/							while(!winFuture.valid() &&																	////////////
		/**/							winFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}			////////////
		/**/							this->registry->set("winner", false);														////////////
		/**/							this->registry->set("score", this->m_score);												////////////
		/**/							this->registry->set("opposant_score",														////////////
		/**/							this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId()));							////////////
		/**/							this->m_score = 0;																			////////////
		/**/						}																								////////////
		/**/						else {																							////////////
		/**/							std::future<bool> winFuture = std::async(std::launch::async, [this]() {						////////////
		/**/								return this->m_networkCtx->send(std::string("equal_score"));							////////////
		/**/							});																							////////////
		/**/							while(!winFuture.valid() &&																	////////////
		/**/							winFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}			////////////
		/**/							this->registry->set("equality", true);														////////////
		/**/							this->registry->set("score", this->m_score);												////////////
		/**/							this->registry->set("opposant_score",														////////////
		/**/							this->m_buzzQuiz->getPlayerScore(this->m_networkCtx->clientId()));							////////////
		/**/							this->m_score = 0;																			////////////
		/**/						}																								////////////
		/**/						this->scene.stop("ui-scene", std::any());														////////////
		/**/						this->scene.start("result-scene", std::any());													////////////
		/**/						this->scene.stop("game-scene", std::any());														////////////
		/**/					}																									////////////
		/**/				}																										////////////
		/**/				else {																									////////////
		/**/					// on envoie une commande pour freezer le client pendant 3s											////////////
		/**/					std::future<bool> wrongAnsFuture = std::async(std::launch::async, [this]() {						////////////
		/**/						return this->m_networkCtx->send(std::string("wrong_answer"));									////////////
		/**/					});																									////////////
		/**/					while(!wrongAnsFuture.valid() &&																	////////////
		/**/					wrongAnsFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}				////////////
		/**/					this->timerSound->resume();																			////////////
		/**/					this->time.removeAllEvents();																		////////////
		/**/					this->m_buzzButton->setInteractive(InteractiveConfig());// on active directement le bouton du serveur///////////
		/**/					this->changeBuzzButtonColor(false);																////////////////
		/**/				}																									////////////////
		/**/			}																										////////////////
		/**/	};																												////////////////
		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////





		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		///								callback appele lorsque le joueur buzz															//////
		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		/**/	this->m_buzzQuiz->onPlayerBuzzed = [this](PlayerId playerId) {															//////
		/**/		this->m_buzzQuiz->playerBuzz(playerId);																				//////
		/**/		PlayerId buzzedPlayerId = this->m_buzzQuiz->getfirstBuzzedPlayer();													//////
		/**/		this->changeBuzzButtonColor(true);																				    //////
		/**/		this->m_buzzButton->disableInteractive(); // on desactive le bouton										            //////
		/**/																															//////
		/**/		if (buzzedPlayerId != this->m_PlayerId) {																			//////
		/**/		// Désactiver les boutons de reponse pour le serveur le temps que le client puisse répondre à la question			//////
		/**/																															//////
		/**/			this->changeAnswerButtonColor(false);																			//////
		/**/			for (size_t i = 0; i < this->m_responseButton.size(); i++) {													//////
		/**/				this->m_responseButton[i]->disableInteractive();															//////
		/**/			}																												//////
		/**/			this->changeBuzzButtonColor(true);																				//////
		/**/			this->m_buzzButton->disableInteractive();																		//////
		/**/																															//////
		/**/		// Envoyer un message pour notifier le client qu il peut repondre													//////
		/**/			std::future<bool> answerFuture = std::async(std::launch::async, [this]() {										//////
		/**/				return this->m_networkCtx->send(std::string("can_answer")); 												//////
		/**/			});																												//////
		/**/			while(!answerFuture.valid() &&																					//////
		/**/				answerFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready){}							//////
		/**/																															//////
		/**/		// le reactiver apres 5s si la reponse est bonne pour passer a la question suivante									//////
		/**/		this->time.addEvent(TimerEventConfig(																				//////
		/**/			/* delay: */		sf::seconds(5),																				//////
		/**/			/* callback: */		[this]() {																					//////
		/**/									this->m_buzzButton->setInteractive(InteractiveConfig());								//////
		/**/									this->changeBuzzButtonColor(false);														//////
		/**/			},																												//////
		/**/			/* repeatCount: */	0,																							//////
		/**/			/* loop: */			false,																						//////
		/**/			/* timeScale: */	1.f,																						//////
		/**/			/* startAt: */		sf::Time::Zero,																				//////
		/**/			/* paused: */		false																						//////
		/**/		));																													//////
		/**/	}																														//////
		/**/	else {																													//////
		/**/		std::future<bool> timeOutFuture = std::async(std::launch::async, [this]() {											//////
		/**/			// Envoyer un message de timeout au client pour freezer son buzzer pendant 5s									//////
		/**/			return this->m_networkCtx->send(std::string("timeout_request")); 												//////
		/**/		});																													//////
		/**/		while (!timeOutFuture.valid() &&																					//////
		/**/			timeOutFuture.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready) {}							//////
		/**/																															//////
		/**/			//changer les bouton du serveur pour le notifier qu il peut repondre a la question								//////
		/**/		for (size_t i = 0; i < 4; ++i) {																					//////
		/**/				this->m_responseButton[i]->setInteractive(InteractiveConfig());												//////	
		/**/		}																													//////
		/**/		this->changeAnswerButtonColor(true);																				//////
		/**/		//deasctiver les boutons du answer du serveur apres 5s																//////
		/**/		this->time.addEvent(TimerEventConfig(																				//////
		/**/			/* delay: */		sf::seconds(5),																				//////
		/**/			/* callback: */		[this]() {																					//////
		/**/									this->changeAnswerButtonColor(false);													//////
		/**/									for (size_t i = 0; i < 4; ++i) {														//////
		/**/										m_responseButton[i]->disableInteractive();											//////
		/**/																															//////
		/**/									}																						//////
		/**/									if(!this->answerChecker && !this->avoid_timer) {										//////
		/**/										//Comme le serveur n a pas repondu a temps alors on desactive son bouton pour		//////
		/**/										//3s et on envoie une commande can_buzz au client pour lui dire qu il peut buzzer	//////
		/**/										std::cout << "Le serveur n a pas répondu à temps !..........................\n\n";	//////											//////
		/**/										this->m_networkCtx->send(std::string("can_buzz"));									//////
		/**/										this->changeBuzzButtonColor(true);													//////
		/**/										this->m_buzzButton->disableInteractive();											//////
		/**/										this->time.addEvent(TimerEventConfig(												//////
		/**/										/* delay: */		sf::seconds(3),													//////
		/**/										/* callback: */		[this]() {														//////
		/**/																this->m_buzzButton->setInteractive(InteractiveConfig());    //////
		/**/																this->changeBuzzButtonColor(false);							//////
		/**/																std::cout << "reactiver !..........................\n\n";	//////
		/**/															},																//////
		/**/										/* repeatCount: */	0,																//////
		/**/										/* loop: */			false,															//////
		/**/										/* timeScale: */	1.f,															//////
		/**/										/* startAt: */		sf::Time::Zero,													//////
		/**/										/* paused: */		false															//////
		/**/										));																					//////
		/**/																															//////
		/**/									}																						//////
		/**/								},																							//////
		/**/			/* repeatCount: */	0,																							//////
		/**/			/* loop: */			false,																						//////
		/**/			/* timeScale: */	1.f,																						//////
		/**/			/* startAt: */		sf::Time::Zero,																				//////
		/**/			/* paused: */		false																						//////
		/**/			));																												//////		
		/**/		}																													//////
		/**/																															//////
		/**/};																														    //////
		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	   ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////                               Callback appele lorsque le serveur reçoit un message du client				///////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**/	this->m_networkCtx->setServerOnMessage([this](unsigned int clientId, const std::string& raw, const std::optional<JSONUtils>& json) {///////
/**/		if (json) {																														///////
/**/			std::cout << json;																											///////
/**/																																		///////
/**/			const auto& j = *json;																										///////
/**/																																		///////
/**/			if (j.contains("resp")) {																									///////
/**/				int resp = static_cast<int>(j["resp"]);																					/////// 
/**/				this->m_buzzQuiz->onPlayerAnswer(this->m_networkCtx->clientId(), resp);													///////
/**/			}																															///////
/**/		}																																///////
/**/		else {																															///////
/**/			std::cout << raw;																											///////
/**/			GameScene::RawValueType rawValue = this->toRawValueType(raw);																///////
/**/			switch (rawValue) {																											///////
/**/			case GameScene::RawValueType::BUZZ:																							///////
/**/				this->m_buzzQuiz->addBuzz(this->m_networkCtx->clientId());																///////
/**/				this->m_buzzQuiz->onPlayerBuzzed(this->m_networkCtx->clientId());														///////
/**/				this->m_networkCtx->send(std::string("receive_buzz"));																	///////
/**/				break;																													///////
/**/			case GameScene::RawValueType::TIME_RECEIVE:																					///////
/**/				this->questionTimerStarted = true;																						///////																					///////
/**/				break;																													///////
/**/																																		///////
/**/			}																															///////
/**/		}																																///////
/**/																																		///////
/**/});																																		///////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	}
	else {
		this->m_PlayerId = m_networkCtx->clientId();
		this->m_topicText->setText(makeToUtf8(this->m_buzzQuiz->topic()));
		this->m_questionText->setText(makeToUtf8(this->m_questionQueue.front().question));
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	///											Buzz du client																	 ////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/**/this->m_buzzButton->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event)////
	/**/{																														/////
	/**/			GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();//////////////////
	/**/			this->buzzSound->play();																	   //////////////////
	/**/			this->m_networkCtx->send(std::string("buzz"));												   //////////////////
	/**/																										   //////////////////
	/**/});//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	////					callback appele lorsque le client repond a une question apres avoir buzzer	            //////
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/**/this->onclientAnswer = [this]() {																			//////
	/**/			this->changeAnswerButtonColor(false);															//////
	/**/			for (size_t i = 0; i < this->m_responseButton.size(); ++i) {									//////
	/**/				this->m_responseButton[i]->disableInteractive();											//////
	/**/			}																								//////
	/**/};																											//////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	///								callback appele lorsque le client reçoit un message du serveur									////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/**/this->m_networkCtx->setClientOnMessage([this](const std::string& raw, const std::optional<JSONUtils>& json) {				////////
	/**/		if (json) {																											////////
	/**/			const auto& j = *json;																							////////
	/**/																															////////
	/**/	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**/	///////traitement de la reception des questions du quiz par le client et affichage de ces questions et choix////////////////////
	/**/	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/**/	/**/	if (j.contains("quiz")) {																					 ///////////
	/**/	/**/		const auto& quiz = j["quiz"];																			 ///////////
	/**/	/**/		for (const auto& q : quiz)																				 ///////////
	/**/	/**/		{																										 ///////////
	/**/	/**/			Question qq;																						 ///////////
	/**/	/**/			qq.question = q.value("question", "");																 ///////////
	/**/	/**/			qq.id = q["id"].get<int>();																			 ///////////
	/**/	/**/			const auto& choices = q["choices"];																	 ///////////
	/**/	/**/			for (size_t i = 0; i < qq.choices.size(); ++i)														 ///////////
	/**/	/**/			{																									 ///////////
	/**/	/**/				if (i < choices.size())																			 ///////////
	/**/	/**/					qq.choices[i] = choices[i].get<std::string>();												 ///////////
	/**/	/**/			}																									 ///////////
	/**/	/**/			this->m_questionQueue.push(qq);																		 ///////////
	/**/	/**/		}																										 ///////////
	/**/	/**/																												 ///////////
	/**/	/**/	}																											 ///////////
	/**/	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/**/	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/**/																														////////////
	/**/																														////////////
	/**/		if (j.contains("id_request")) {																					////////////	
	/**/			this->m_networkCtx->setClientId(j["id_request"].get<int>());												////////////
	/**/		}																												////////////
	/**/		if (j.contains("topic")) {																						////////////
	/**/			this->m_topicText->setText(j["topic"].get<std::string>());													////////////		
	/**/		}																												////////////
	/**/		if (j.contains("update_score")) {																				////////////
	/**/			this->good_answerSound->play();																				////////////
	/**/			this->registry->set("ui-score", std::to_string(j["update_score"].get<unsigned int>()));						////////////
	/**/			this->m_score = j["update_score"].get<unsigned int>();														////////////
	/**/			this->registry->set("score", this->m_score);																////////////
	/**/		}																												////////////
	/**/																														////////////
	/**/		if (j.contains("update_opposant_score")) {																		////////////
	/**/			this->m_opposantScore = j["update_opposant_score"].get<unsigned int>();										////////////
	/**/			this->registry->set("ui-opposant-score", std::to_string(this->m_opposantScore));							////////////
	/**/																														////////////
	/**/		}																												////////////
	/**/		if (j.contains("time")) {																						////////////
	/**/			this->registry->set("ui-temps", "Temps : " + std::to_string(j["time"].get<int>()));							////////////
	/**/			std::future<bool> sendTimefuture = std::async(std::launch::async, [this]() {								////////////
	/**/				return this->m_networkCtx->send(std::string("time_receive"));											////////////
	/**/			});																											////////////
	/**/		}																												////////////
	/**/																														////////////
	/**/	}																													////////////
	/**/	else {																												////////////
	/**/		GameScene::RawValueType rawValue = this->toRawValueType(raw);													////////////
	/**/		switch (rawValue) {																								////////////
	/**/			case GameScene::RawValueType::CAN_BUZZ:																		////////////
	/**/				this->m_buzzButton->setInteractive(InteractiveConfig());												////////////
	/**/				this->changeBuzzButtonColor(false);																		////////////
	/**/				break;																									////////////
	/**/			case GameScene::RawValueType::YOU_WIN: {																	////////////
	/**/				this->time.addEvent(TimerEventConfig(																	////////////
	/**/					/* delay: */		sf::seconds(1),																	////////////
	/**/					/* callback: */		[this]() {																		////////////
	/**/											this->map.clear();															////////////
	/**/											this->map.insert({ "winner", true });										////////////
	/**/											this->map.insert({"opposant_score", this->m_opposantScore});				////////////
	/**/											this->map.insert({ "score", this->m_score });								////////////
	/**/											this->startResultScene(this->map);											////////////
	/**/										},																				////////////
	/**/					/* repeatCount: */	0,																				////////////
	/**/					/* loop: */			false,																			////////////
	/**/					/* timeScale: */	1.f,																			////////////
	/**/					/* startAt: */		sf::Time::Zero,																	////////////
	/**/					/* paused: */		false																			////////////
	/**/				));																										////////////
	/**/				break;																									////////////
	/**/			}																											////////////
	/**/			case GameScene::RawValueType::YOU_LOSE:{																	////////////
	/**/				this->time.addEvent(TimerEventConfig(																	////////////
	/**/					/* delay: */		sf::seconds(1),																	////////////
	/**/					/* callback: */		[this]() {																		////////////
	/**/											this->map.clear();															////////////
	/**/											this->map.insert({ "winner", false });										////////////
	/**/											this->map.insert({ "opposant_score", this->m_opposantScore });				////////////
	/**/											this->map.insert({ "score", this->m_score });								////////////
	/**/											this->startResultScene(this->map);											////////////
	/**/										},																				////////////
	/**/					/* repeatCount: */	0,																				////////////
	/**/					/* loop: */			false,																			////////////
	/**/					/* timeScale: */	1.f,																			////////////
	/**/					/* startAt: */		sf::Time::Zero,																	////////////
	/**/					/* paused: */		false																			////////////
	/**/				));																										////////////
	/**/				break;																									////////////
	/**/			}																											////////////
	/**/			case GameScene::RawValueType::TIMEOUT_REQUEST:																////////////
	/**/					this->changeBuzzButtonColor(true);																	////////////
	/**/					this->m_buzzButton->disableInteractive();															////////////
	/**/					this->time.addEvent(TimerEventConfig(																////////////
	/**/						/* delay: */		sf::seconds(5),																////////////
	/**/						/* callback: */		[this]() {																	////////////
	/**/												this->m_buzzButton->setInteractive(InteractiveConfig());				////////////
	/**/												this->changeBuzzButtonColor(false);										////////////
	/**/											},																			////////////
	/**/						/* repeatCount: */	0,																			////////////
	/**/						/* loop: */			false,																		////////////
	/**/						/* timeScale: */	1.f,																		////////////
	/**/						/* startAt: */		sf::Time::Zero,																////////////
	/**/						/* paused: */		false																		////////////
	/**/					));																									////////////
	/**/			break;																										////////////
	/**/			case GameScene::RawValueType::NEXT_QUESTION:																////////////
	/**/			{																											////////////
	/**/				this->timerSound->stop();																				////////////
	/**/				this->m_questionQueue.pop();																			////////////
	/**/				Question q = this->m_questionQueue.front();																////////////
	/**/				this->changeAnswerButtonColor(false);																	////////////
	/**/				this->m_questionText->setText(makeToUtf8(q.question));													////////////
	/**/				this->affectTextToAnswerButton(q);																		////////////
	/**/				this->time.removeAllEvents();																			////////////
	/**/				this->m_buzzButton->setInteractive(InteractiveConfig());												////////////
	/**/				this->changeBuzzButtonColor(false);																		////////////
	/**/			break;																										////////////
	/**/			}																											////////////
	/**/																														////////////
	/**/			case GameScene::RawValueType::WRONG_ANSWER:																	////////////
	/**/				this->bad_answerSound->play();																			////////////
	/**/				this->timerSound->resume();																				////////////
	/**/				this->changeAnswerButtonColor(false);																	////////////
	/**/				for (size_t i = 0; i < this->m_responseButton.size(); ++i) {											////////////
	/**/					this->m_responseButton[i]->disableInteractive();													////////////
	/**/				}																										////////////
	/**/				this->changeBuzzButtonColor(true);																		////////////
	/**/				this->m_buzzButton->disableInteractive();																////////////
	/**/				this->answerChecker = false;																			////////////
	/**/				this->time.addEvent(TimerEventConfig(																	////////////
	/**/					/* delay: */		sf::seconds(3),																	////////////
	/**/					/* callback: */		[this]() {																		////////////
	/**/											this->m_buzzButton->setInteractive(InteractiveConfig());					////////////
	/**/											this->changeBuzzButtonColor(false);											////////////
	/**/										},																				////////////
	/**/					/* repeatCount: */	0,																				////////////
	/**/					/* loop: */			false,																			////////////
	/**/					/* timeScale: */	1.f,																			////////////
	/**/					/* startAt: */		sf::Time::Zero,																	////////////
	/**/					/* paused: */		false																			////////////
	/**/				));																										////////////
	/**/			break;																										////////////
	/**/			case GameScene::RawValueType::CAN_ANSWER:																	////////////
	/**/				for (size_t i = 0; i < this->m_responseButton.size(); ++i) {											////////////
	/**/					m_responseButton[i]->setInteractive(InteractiveConfig());											////////////
	/**/				}																										////////////
	/**/				this->changeAnswerButtonColor(true);																	////////////
	/**/																														////////////
	/**/				////On desactive les boutons de reponse meme si pas repondu a temps										////////////
	/**/				this->time.addEvent(TimerEventConfig(																	////////////
	/**/					/* delay: */		sf::seconds(5),																	////////////
	/**/					/* callback: */		[this]() {																		////////////
	/**/											this->changeAnswerButtonColor(false);										////////////
	/**/											for (size_t i = 0; i < this->m_responseButton.size(); ++i) {				////////////
	/**/												this->m_responseButton[i]->disableInteractive();						////////////
	/**/											}																			////////////
	/**/											if (!this->answerChecker) {													////////////
	/**/												this->time.addEvent(TimerEventConfig(									////////////
	/**/													/* delay: */		sf::seconds(3),									////////////
	/**/													/* callback: */		[this]() {										////////////
	/**/													this->m_buzzButton->setInteractive(InteractiveConfig());			////////////
	/**/																			this->changeBuzzButtonColor(false);			////////////
	/**/																		},												////////////
	/**/													/* repeatCount: */	0,												////////////
	/**/													/* loop: */			false,											////////////
	/**/													/* timeScale: */	1.f,											////////////
	/**/													/* startAt: */		sf::Time::Zero,									////////////
	/**/													/* paused: */		false											////////////
	/**/												));																		////////////
	/**/											}																			////////////
	/**/										},																				////////////
	/**/					/* repeatCount: */	0,																				////////////
	/**/					/* loop: */			false,																			////////////
	/**/					/* timeScale: */	1.f,																			////////////
	/**/					/* startAt: */		sf::Time::Zero,																	////////////
	/**/					/* paused: */		false																			////////////
	/**/				));																										////////////
	/**/			break;																										////////////
	/**/			case GameScene::RawValueType::STOP_TIMER:																	////////////
	/**/				this->questionTimerStarted = false;																		////////////
	/**/			break;																										////////////
	/**/			case GameScene::RawValueType::RECEIVE_BUZZ:																	////////////
	/**/				this->changeBuzzButtonColor(true);																		////////////
	/**/				this->m_buzzButton->disableInteractive();																////////////
	/**/			break;																										////////////
	/**/			case GameScene::RawValueType::EQUAL_SCORE:																	////////////
	/**/			{																											////////////
	/**/				this->time.addEvent(TimerEventConfig(																	////////////
	/**/					/* delay: */		sf::seconds(1),																	////////////
	/**/					/* callback: */		[this]() {																		////////////
	/**/											this->map.clear();															////////////
	/**/											this->map.insert({ "equality", false });									////////////
	/**/											this->map.insert({ "opposant_score", this->m_opposantScore });				////////////
	/**/											this->map.insert({ "score", this->m_score });								////////////
	/**/											this->startResultScene(this->map);											////////////
	/**/										},																				////////////
	/**/					/* repeatCount: */	0,																				////////////
	/**/					/* loop: */			false,																			////////////
	/**/					/* timeScale: */	1.f,																			////////////
	/**/					/* startAt: */		sf::Time::Zero,																	////////////
	/**/					/* paused: */		false																			////////////
	/**/				));																										////////////
	/**/				break;																									////////////
	/**/			}																											////////////
	/**/			default:																									////////////
	/**/			break;																										////////////
	/**/		}																												////////////
	/**/																														////////////
	/**/	}																													////////////
	/**/});																														////////////
	/**/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	}
}

void GameScene::soloGameplay()
{
	if (!m_buzzQuiz) {
		std::cout << "BuzzQuiz non initialise en mode solo.\n";
		return;
	}
	this->m_questions = this->m_buzzQuiz->questions();
	this->m_currentQuestionIndex = 0;
	this->m_hasBuzzed = false;
	this->m_inputLocked = false;
	this->m_score = 0;
	this->m_isSoloWin = false;

	// UI score/timer (solo) affichés par UIScene
	this->registry->set("ui-score", "0");
	this->registry->set("ui-temps", "Temps: " + std::to_string(static_cast<int>(this->questionTimeLimit.asSeconds())));

	if (m_questions.empty()) {
		std::cout << "Aucune question disponible en mode solo.\n";
		return;
	}

	// Zone de jeu centrée horizontalement (2048 / 2 = 1024)
	float centerX = 1024.f;
	float questionY = 250.f;

	// Titre du quiz (topic) centré en haut
	m_topicText = this->add.text(centerX, 120.f, makeToUtf8(this->m_buzzQuiz->topic()), TextStyleConfig("lovely", 40, FontStyle::Regular, sf::Color::White));

	// Score / timer : affichage pris en charge par UIScene (bloc sous l'avatar)

	// Question centrée
	m_questionText = this->add.text(centerX, questionY, "", TextStyleConfig("lovely", 30, FontStyle::Regular, sf::Color::White));

	// Réponses sous la question, espacées verticalement
	float firstChoiceY = questionY + 80.f;
	float choiceSpacing = 50.f;
	m_choiceTexts[0] = this->add.text(centerX, firstChoiceY + choiceSpacing * 0, "", TextStyleConfig("lovely", 30, FontStyle::Regular, sf::Color::White));
	m_choiceTexts[1] = this->add.text(centerX, firstChoiceY + choiceSpacing * 1, "", TextStyleConfig("lovely", 30, FontStyle::Regular, sf::Color::White));
	m_choiceTexts[2] = this->add.text(centerX, firstChoiceY + choiceSpacing * 2, "", TextStyleConfig("lovely", 30, FontStyle::Regular, sf::Color::White));
	m_choiceTexts[3] = this->add.text(centerX, firstChoiceY + choiceSpacing * 3, "", TextStyleConfig("lovely", 30, FontStyle::Regular, sf::Color::White));

	// Message d'état (buzzer, résultat) sous les réponses
	m_resultText = this->add.text(centerX, firstChoiceY + choiceSpacing * 4 + 40.f, "Appuyez sur Espace pour buzzer", TextStyleConfig("lovely", 28, FontStyle::Regular, sf::Color::Yellow));

	this->loadCurrentSoloQuestion();

	this->input.keyboard.events.on(KeyboardPluginEventType::ANY_KEY_DOWN, [this](const Event<KeyboardPluginEventType>& event)
		{
			if (m_currentQuestionIndex >= static_cast<int>(m_questions.size())) {
				std::cout << "[SOLO] Ignored key: quiz termine.\n";
				return;
			}
			if (m_inputLocked) {
				std::cout << "[SOLO] Ignored key: input verrouille.\n";
				return;
			}

			KeyboardEventData eventData = event.getDataAs<KeyboardEventData>();
			std::string keyName = eventData.event.getKeyName();
			std::cout << "[SOLO] Key received: " << keyName
				<< " | hasBuzzed=" << (m_hasBuzzed ? "true" : "false") << "\n";

			if (keyName == "Space" && !m_hasBuzzed)
			{
				m_hasBuzzed = true;
				this->buzzSound->play();
				this->timeSinceBuzz = this->time.getNow();
				std::cout << "[SOLO] BUZZ!\n";
				if (m_resultText)
					m_resultText->setText("BUZZ! Choisissez 1, 2, 3 ou 4");
				if (m_buzzQuiz)
					m_buzzQuiz->playerBuzz(0);
				return;
			}

			if (!m_hasBuzzed) {
				std::cout << "[SOLO] Reponse ignoree: il faut buzzer d'abord.\n";
				return;
			}

			int choice = -1;
			if (keyName == "Num1" || keyName == "Numpad1" || keyName == "1") choice = 1;
			else if (keyName == "Num2" || keyName == "Numpad2" || keyName == "2") choice = 2;
			else if (keyName == "Num3" || keyName == "Numpad3" || keyName == "3") choice = 3;
			else if (keyName == "Num4" || keyName == "Numpad4" || keyName == "4") choice = 4;

			if (choice < 0) {
				std::cout << "[SOLO] Touche non mappée pour réponse: " << keyName << "\n";
				return;
			}

			if (m_questions.empty() || !m_resultText)
				return;

			const Question& current = m_questions[m_currentQuestionIndex];
			std::cout << "[SOLO] Answer chosen=" << choice
				<< " | expected=" << current.correctIndex
				<< " | questionIndex=" << m_currentQuestionIndex << "\n";
			if (choice == current.correctIndex) {
				const sf::Time now = this->time.getNow();
				const sf::Time elapsedSinceQuestionStart = now - this->questionStartTime;
				const sf::Time remaining = this->questionTimeLimit - elapsedSinceQuestionStart;
				const int pointsGagnes = static_cast<int>(remaining > sf::Time::Zero ? remaining.asSeconds() : 0.f);
				this->m_score += pointsGagnes;
				std::cout << "[SOLO] Correct! +" << pointsGagnes << " points | total=" << this->m_score << "\n";
				this->registry->set("ui-score", std::to_string(this->m_score));
				m_resultText->setText("Bonne reponse ! +" + std::to_string(pointsGagnes) + " pts");
			}
			else {
				std::cout << "[SOLO] Wrong answer.\n";
				m_resultText->setText("Mauvaise reponse.");
			}

			this->advanceSoloQuestion();
		});
}

void GameScene::loadCurrentSoloQuestion()
{
	if (this->m_currentQuestionIndex >= static_cast<int>(this->m_questions.size()))
		return;

	const Question& q = this->m_questions[this->m_currentQuestionIndex];
	if (this->m_questionText) this->m_questionText->setText(makeToUtf8(q.question));
	if (this->m_choiceTexts[0]) this->m_choiceTexts[0]->setText("1. " + makeToUtf8(q.choices[0]));
	if (this->m_choiceTexts[1]) this->m_choiceTexts[1]->setText("2. " + makeToUtf8(q.choices[1]));
	if (this->m_choiceTexts[2]) this->m_choiceTexts[2]->setText("3. " + makeToUtf8(q.choices[2]));
	if (this->m_choiceTexts[3]) this->m_choiceTexts[3]->setText("4. " + makeToUtf8(q.choices[3]));
	if (this->m_resultText) this->m_resultText->setText("Appuyez sur Espace pour buzzer");
	this->registry->set("ui-temps", "Temps: " + std::to_string(static_cast<int>(this->questionTimeLimit.asSeconds())));

	this->m_hasBuzzed = false;
	this->m_inputLocked = false;
	this->questionStartTime = this->time.getNow();
	this->timeSinceBuzz = sf::Time::Zero;
	this->questionTimerStarted = true;
}

void GameScene::advanceSoloQuestion()
{
	++this->m_currentQuestionIndex;

	if (this->m_currentQuestionIndex >= static_cast<int>(this->m_questions.size())) {
		this->questionTimerStarted = false;
		this->m_hasBuzzed = false;
		this->m_inputLocked = true;
		this->m_isSoloWin = (this->m_score >= this->m_minScoreSolo);
		this->m_soloResultData["score"] = this->m_score;
		this->m_soloResultData["minScore"] = this->m_minScoreSolo;
		this->m_soloResultData["isWin"] = this->m_isSoloWin;

		if (this->m_resultText) {
			this->m_resultText->setText(
				"Fin du quiz ! Score: " + std::to_string(this->m_score) +
				" / " + std::to_string(this->m_minScoreSolo) +
				(this->m_isSoloWin ? " - Gagne" : " - Perdu")
			);
		}
		this->registry->set("ui-temps", "Temps: 0");

		// Enregistrer les résultats pour la scène de résultats solo
		this->registry->set("score", this->m_score);
		this->registry->set("minScore", this->m_minScoreSolo);
		this->registry->set("winner", this->m_isSoloWin);
		this->scene.start("result-scene", std::any());
		this->scene.stop("ui-scene", std::any());
		this->scene.stop("game-scene", std::any());

		return;
	}

	this->loadCurrentSoloQuestion();
}

void GameScene::startResultScene(const std::unordered_map<std::string, std::any>& m)
{

	for (auto const& [key, value] : m) {
		this->registry->set(key, value);
	}

	this->timerSound->stop();
	this->scene.stop("ui-scene", std::any());
	this->scene.stop("game-scene", std::any());
	this->scene.start("result-scene", std::any());
}



GameScene::RawValueType GameScene::toRawValueType(const std::string& s)
{
	if (s == "buzz") return GameScene::RawValueType::BUZZ;
	if (s == "can_buzz") return GameScene::RawValueType::CAN_BUZZ;
	if (s == "you_win")   return GameScene::RawValueType::YOU_WIN;
	if (s == "timeout_request")   return GameScene::RawValueType::TIMEOUT_REQUEST;
	if (s == "next_question")   return GameScene::RawValueType::NEXT_QUESTION;
	if (s == "can_answer") return GameScene::RawValueType::CAN_ANSWER;
	if (s == "wrong_answer") return GameScene::RawValueType::WRONG_ANSWER;
	if (s == "you_lose")   return GameScene::RawValueType::YOU_LOSE;
	if (s == "load_questions")   return GameScene::RawValueType::LOAD_QUESTIONS;
	if (s == "stop_timer")   return GameScene::RawValueType::STOP_TIMER;
	if (s == "receive_buzz")   return GameScene::RawValueType::RECEIVE_BUZZ;
	if (s == "time_receive")   return GameScene::RawValueType::TIME_RECEIVE;
	if (s == "equal_score")   return GameScene::RawValueType::EQUAL_SCORE;
	throw std::runtime_error("Unknown raw value");
}

void GameScene::createAnswerButton(PlayerId p_id)
{
	float x = 1024.f;
	float y = 300.f;
	for (size_t i = 0; i < this->m_responseButton.size(); ++i) {
		m_responseButton[i] = this->add.rectangle(x, y, 500.f, 80.f, sf::Color::Blue);
		y += 90;

		if (this->m_gameMode == M_GAMEMODE::NETWORKING) {
			if (this->m_networkCtx->isHosting()) {

				//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
				///												reponse de la part du serveur												  ////////////
				//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
				/**/m_responseButton[i]->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this,p_id, i](const Event<GameObjectEventType>& event){///
				/**/																																//////
				/**/			GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();						//////
				/**/			this->changeAnswerButtonColor(false);																				//////
				/**/			int ans_number = static_cast<int>(i) + 1;																			//////
				/**/			this->answerChecker = true;																							//////
				/**/			this->m_buzzQuiz->onPlayerAnswer(p_id, ans_number);																	//////
				/**/});																																//////	
				//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
				//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

			}
			else {
				/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
				///												reponse de la part du client												  ///////////
				/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
				/**/m_responseButton[i]->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this, i](const Event<GameObjectEventType>& event) {//////
				/**/																																/////
				/**/			GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();						/////
				/**/			this->timerSound->pause();																							/////
				/**/			this->answerChecker = true;																							/////
				/**/			JSONUtils j; j["type"] = "answer"; j["resp"] = i + 1;																/////
				/**/			this->m_networkCtx->send(j.dump());																					/////
				/**/			this->onclientAnswer();																								/////
				/**/	});																															/////	
				/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
				/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			}
		}
	}

}

void GameScene::createAnswerText()
{
	for (size_t i = 0; i < this->m_responseButton.size(); ++i)
	{
		sf::Vector2f pos = this->m_responseButton[i]->position;
		this->m_responseText[i] = this->add.text(pos.x, pos.y, "" , TextStyleConfig("lovely", 30, FontStyle::Regular, sf::Color::White));
	}
}

void GameScene::affectTextToAnswerButton(Question q)
{
	for (size_t i = 0; i < this->m_responseButton.size() && i < q.choices.size(); ++i)
	{
		std::string choiceText = q.choices[i];
		this->m_responseText[i]->setText(makeToUtf8(choiceText));
	}
	this->changeAnswerButtonColor(false);
	if (this->m_networkCtx->isHosting()) {
		//on remet les points du scoring au maximum
		this->scoringTime = sf::seconds(20);
		//On redemarre le timer pour la nouvelle question
		this->questionTimerStarted = true;
	}
	this->timerSound->play();
}