#pragma once

#include <array>
#include <string>
#include <vector>

struct Question
{
	int id{ 0 };
	std::string question;
	std::array<std::string, 4> choices;
	int correctIndex{ 0 };
};

std::string questionToJson(const Question& q);

