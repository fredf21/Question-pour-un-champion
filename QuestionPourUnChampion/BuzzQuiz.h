#pragma once
#include "NetworkSystemCtx.h"
#include <queue>
#include "QuestionModel.h"

class BuzzQuiz
{
	public:
		using playerId = unsigned int;
		using playerCanBuzz = bool;
		using playerCanAnswer = bool;

		using playerScore = unsigned int;

		BuzzQuiz(const JSONUtils& questions);
		BuzzQuiz(const std::string& questionsString);
		bool answerToQuestion(playerId player, int answer, bool& has_next_question);
		bool nextQuestion();
		void playerBuzz(playerId player);
		unsigned int currentQuestionIndex() const { return m_current_question_index; }
		void addBuzz(playerId player);
		unsigned int getPlayerScore(playerId player) const { return m_scores.at(player); }
		unsigned int getfirstBuzzedPlayer();
		void resetBuzzers();
		std::string topic() const { return m_topic; }
		void setTopic(const std::string& topic) { m_topic = topic; }
		std::function<void(playerId)> onPlayerBuzzed;
		std::function<void(playerId, int answerId)> onPlayerAnswer;
		std::vector<Question> questions() const;
		unsigned int calculateScore(playerId, unsigned int pts);
		void reset();
		~BuzzQuiz();

	private:
		sf::Time m_question_timeout = sf::seconds(10);
		sf::Time m_time_freeze = sf::seconds(1);
		sf::Time m_buzzer_time_freeze = sf::seconds(2);
		std::array<playerId, 2> m_players;
		std::vector<Question> m_questions;
		unsigned int m_current_question_index{ 0 };
		std::unordered_map<playerId, playerScore> m_scores;
		std::unordered_map<playerId, playerCanBuzz> m_playerCanbuzz;
		std::unordered_map<playerId, playerCanAnswer> m_playerCanAnswer;
		std::queue<playerId> m_buzzQueue;
		std::string m_topic;



};

