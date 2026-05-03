/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#pragma once

#include <vector>
#include <array>
#include "Scene.h"
#include "QuestionModel.h"
#include "NetworkSystemCtx.h"
#include "Text.h" 
#include "BuzzQuiz.h"
#include <future>

class GameScene : public Scene
{
public:

	GameScene(Game* game);

protected:

#pragma region Inherited via Scene

	/// <summary>
	/// Configure this scene cycle
	/// </summary>
	void init(std::any sceneData) override;

	/// <summary>
	/// Queue assets for downloading
	/// </summary>
	void preload() override;

	/// <summary>
	/// Create game objects with loaded assets
	/// </summary>
	void create(std::any sceneData) override;

	/// <summary>
	/// Work on game objects at each game step
	/// </summary>
	void update(sf::Time time, sf::Time delta) override;

#pragma endregion

private:

	std::vector<Question> m_questions;
	int m_currentQuestionIndex{ 0 };
	NetworkSystemCtx* m_networkCtx{ nullptr };

	Text* m_questionText{ nullptr };
	Text* m_topicText{ nullptr };
	// Cette partie doit etre dans l UIScene mais pour des rasions de test de fonctionalité elle est dans la GameScene pour le moment

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	Text* m_choiceTexts[4]{ nullptr, nullptr, nullptr, nullptr };
	Text* m_resultText{ nullptr };
	JSONUtils msg;

	void networkGameplay();
	void soloGameplay();

	enum class M_GAMEMODE{
		NETWORKING,
		SOLO
	};
	M_GAMEMODE m_gameMode;

	BuzzQuiz* m_buzzQuiz{ nullptr };
	std::string m_avatarKey;
	std::string m_opposantAvatarKey;
	Image* m_avatarImg{ nullptr };
	Image* m_opposantAvatarImg{ nullptr };
	Text* m_opposantScoreText{ nullptr };



	Text* m_buzzText{ nullptr };
	RectangleShape* m_buzzButton{ nullptr };
	
	enum class RawValueType {
		BUZZ,				/* ENVOYER PAR LE CLIENT AU SERVEUR POUR LUI DIRE QU IL A BUZZER*/
		CAN_BUZZ,			/* ENVOYER PAR LE SERVEUR AU CLIENT POUR LUI DIRE QU IL	PEUT BUZZER*/
		TIMEOUT_REQUEST,	/* ENVOYER PAR LE SERVEUR AU CLIENT POUR FREEZER LES BOUTONS*/
		WRONG_ANSWER,		/* ENVOYER PAR LE SERVEUR AU CLIENT POUR LE NOTIFIER UNE MAUVAISE REPONSE DE SA PART ET FREEZE POUR 2S*/
		CAN_ANSWER,         /* ENVOYER PAR LE SERVEUR AU CLIENT POUR LUI DIRE QU IL PEUT REPONDRE CA DEFREEZE LES BOUTONS*/
		NEXT_QUESTION,      /* ENVOYER PAR LE SERVEUR AU CLIENT POUR LUI DIRE QU IL PEUT CHARGER LA NOUVELLE REPONSE*/
		YOU_WIN,			/* ENVOYER PAR LE SERVEUR AU CLIENT POUR LUI DIRE QU IL A GAGNER LA PARTIE*/
		YOU_LOSE,			/* ENVOYER PAR LE SERVEUR AU CLIENT POUR LUI DIRE QU IL A PERDU LA PARTIE*/
		ANSWER,				/* ENVOYER PAR LE CLIENT AU SERVEUR POUR LUI DIRE QU IL A REPONDU*/
		LOAD_QUESTIONS,	    /* ENVOYER PAR LE SERVEUR AU CLIENT POUR LA RECEPTION DES QUESTIONS DU QUIZ*/
		ID_REQUEST,			/* ENVOYER PAR LE SERVEUR AU CLIENT POUR LUI NOTIFIER SON ID*/
		STOP_TIMER,			/* ENVOYER PAR LE SERVEUR AU CLIENT POUR LUI DIRE D ARRETER SON TIMER*/
		RECEIVE_BUZZ,		/* ENVOYER PAR LE SERVEUR AU CLIENT POUR LUI DIRE DE GRISER SON BOUTON BUZZ*/
		TIME_RECEIVE,		/* ENVOYER PAR LE CLIENT AU SERVEUR POUR LUI DIRE QU IL A COMMENCER*/
		EQUAL_SCORE,		/* ENVOYER PAR LE SERVEUR AU CLIENT POUR LUI DIRE QUE LES SCORES SONT EGAUX*/


	};
	RawValueType toRawValueType(const std::string& s);
	using PlayerId = unsigned int;
	PlayerId m_PlayerId{ 0 };
	TimerEvent* freezeBuzzer{ nullptr };
	bool hasNextQuestion{ false };

	std::array<RectangleShape* , 4> m_responseButton;
	std::array<Text*, 4> m_responseText;

	void createAnswerButton(PlayerId p_id = 0);
	void createAnswerText();
	void affectTextToAnswerButton(Question q);
	void loadCurrentSoloQuestion();
	void advanceSoloQuestion();
	std::function<void()> onclientAnswer;

	std::queue<Question> m_questionQueue;
	//bool m_hasAnswered{ false };
	bool m_hasBuzzed{ false };
	std::function<void(const bool canAnswer)> changeAnswerButtonColor;
	std::function<void(const bool isbuzzed)> changeBuzzButtonColor;
	//void refreshQuestionDisplay();
	sf::Time questionStartTime{ sf::seconds(20)};
	bool questionTimerStarted{ false };
	sf::Time questionTimeLimit{ sf::seconds(20) };
	sf::Time answerTimeLimit{ sf::seconds(5) };
	sf::Time timeSinceBuzz{ sf::Time::Zero };
	sf::Time elapsedTime{ sf::Time::Zero };
	unsigned int m_score{ 0 };
	unsigned int m_opposantScore{ 0 };
	int m_minScoreSolo{ 50 };
	bool m_isSoloWin{ false };
	bool m_inputLocked{ false };
	JSONUtils m_soloResultData;
	sf::Time scoringTime{ sf::seconds(20) };
	bool answerChecker{ false };
	bool avoid_timer{ false };

	BaseSound* buzzSound { nullptr };
	BaseSound* bad_answerSound{ nullptr };
	BaseSound* good_answerSound{ nullptr };
	BaseSound* timerSound{ nullptr };

	void startResultScene(const std::unordered_map<std::string, std::any >& m);
	std::unordered_map<std::string, std::any> map;
};
