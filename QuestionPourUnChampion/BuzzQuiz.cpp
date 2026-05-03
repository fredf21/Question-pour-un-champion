#include "BuzzQuiz.h"

BuzzQuiz::BuzzQuiz(const JSONUtils& questions)
{
	this->m_questions.reserve(5);
	if(questions.contains("topic"))
		this->m_topic = questions["topic"].get<std::string>();
	if (questions.contains("quiz") && questions["quiz"].is_array()) {
		for (const auto& question : questions["quiz"]) {
			this->m_questions.push_back({
				question["id"].get<int>(),
				question["question"].get<std::string>(),
				{
					question["choices"][0].get<std::string>(),
					question["choices"][1].get<std::string>(),
					question["choices"][2].get<std::string>(),
					question["choices"][3].get<std::string>(),
				},
				question["answer"].get<int>()
			});
			//std::string qtext = question["question"].get<std::string>();
		}
	}
	this->m_current_question_index = 1;
	this->m_players[0] = 0;
	this->m_players[1] = 1;
	this->m_scores[this->m_players[0]] = 0;
	this->m_scores[this->m_players[1]] = 0;
}

BuzzQuiz::BuzzQuiz(const std::string& questionsString) : BuzzQuiz(JSONUtils::parse(questionsString))
{
}

bool BuzzQuiz::answerToQuestion(playerId player, int answer, bool& has_next_question)
{
	//std::cout << "Answer correct index " << m_questions.at(m_current_question_index - 1).correctIndex << " answered correctly !\n\n";
	if (answer == m_questions.at(m_current_question_index-1).correctIndex) {
		for (auto& [p, canBuzz] : this->m_playerCanbuzz) {
			canBuzz = true;
		}
		has_next_question = this->nextQuestion();
		return true;
	}
	has_next_question = true;
	return false;
}

bool BuzzQuiz::nextQuestion()
{
	if (this->m_current_question_index < 5) {
		//std::cout << "current index before inc:  " << this->m_current_question_index << ".............\n\n";
		++this->m_current_question_index;
		//std::cout << "current index after inc:  "<< this->m_current_question_index<<".............\n\n";
		return true;
	}
	return false;
}

void BuzzQuiz::playerBuzz(playerId player)
{
	if (this->m_playerCanbuzz[player]) {
		this->m_playerCanbuzz[player] = false;
	}
}

void BuzzQuiz::addBuzz(playerId player)
{
	this->m_buzzQueue.push(player);
}

unsigned int BuzzQuiz::getfirstBuzzedPlayer()
{
	if (!m_buzzQueue.empty()) {
		unsigned int firstBuzzedPlayer = this->m_buzzQueue.front();
		while(!m_buzzQueue.empty())
			this->m_buzzQueue.pop();
		return firstBuzzedPlayer;
	}
	return 0;
}

void BuzzQuiz::resetBuzzers()
{
	while (!this->m_buzzQueue.empty()) {
		this->m_buzzQueue.pop();
	}

}

std::vector<Question> BuzzQuiz::questions() const
{
	return this->m_questions;
}

unsigned int BuzzQuiz::calculateScore(playerId p_id, unsigned int pts)
{
	this->m_scores[p_id] += pts;
	return this->m_scores[p_id];
}

void BuzzQuiz::reset()
{
	this->~BuzzQuiz();
}

BuzzQuiz::~BuzzQuiz()
{
}
