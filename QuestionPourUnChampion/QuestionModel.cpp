#include "QuestionModel.h"
#include "JSONUtils.h"
#include <iostream>

std::string questionToJson(const Question& q) {
    JSONUtils json;
    json["type"] = "Question";
    json["question"] = q.question;
    json["correctIndex"] = q.correctIndex;
    json["choices"] = { q.choices[0], q.choices[1], q.choices[2], q.choices[3] };
    return json.dump();
}