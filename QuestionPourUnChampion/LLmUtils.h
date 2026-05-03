#pragma once
#include <string>
#include "llama.h"
#include <stdexcept>
#include <vector>

static std::string make_qwen_json_quizprompt(const std::string& topic) {
std::string prompt = R"(You are a strict JSON generator.

CRITICAL RULES:
- Output ONLY valid JSON.
- No markdown.
- No explanations.
- No comments.
- No text before or after the JSON.
- Use only double quotes.
- Avoid backslashes (\).
- Do NOT use // or /* */.
- Avoid escape sequences like \n or \t.
- All text must be plain and simple.
- Use only letters, numbers, spaces, and basic punctuation.
- Keep questions short and clean.

TASK:
Generate a multiple choice quiz in the style of Questions pour un champion.

CONSTRAINTS:
- Exactly 5 questions.
- Each question has exactly 4 choices.
- Only ONE correct answer.
- ids MUST be 1,2,3,4.
- The "answer" field is the correct index (1,2,3, 4).
- Wrong answers must be believable but incorrect.
- Do not close the JSON object until you have produced exactly 5 quiz items.
- Use French language for questions and choices.

OUTPUT SCHEMA (STRICT, EXACTLY 5 ITEMS):
{
  "topic": "string",
  "quiz": [
    {
      "id": 1,
      "question": "string",
      "choices": ["string","string","string","string"],
      "answer": -1
    },
    {
      "id": 2,
      "question": "string",
      "choices": ["string","string","string","string"],
      "answer": -1
    },
    {
      "id": 3,
      "question": "string",
      "choices": ["string","string","string","string"],
      "answer": -1
    },
    {
      "id": 4,
      "question": "string",
      "choices": ["string","string","string","string"],
      "answer": -1
    },
    {
      "id": 5,
      "question": "string",
      "choices": ["string","string","string","string"],
      "answer": -1
    }
  ]
}

TOPIC:
)";

    prompt += topic;

    prompt += R"(

OUTPUT:
)";

    return prompt;
}

static std::string token_piece(const llama_vocab* vocab, llama_token tok) {
    char buf[8 * 1024];
    int n = llama_token_to_piece(vocab, tok, buf, sizeof(buf), 0, true);
    if (n <= 0) return {};
    return std::string(buf, buf + n);
}

static std::string generate_json_quiz_v2(
    llama_context* ctx,
    llama_model* model,
    const std::string& topic,
    int max_new_tokens = 1600,
    float temp = 0.2f,
    float top_p = 0.9f,
    float repeat_penalty = 1.1f,
    int seed = 1234
) {
    if (!ctx || !model) throw std::runtime_error("ctx/model null");

    const llama_vocab* vocab = llama_model_get_vocab(model);
    const std::string prompt = make_qwen_json_quizprompt(topic);

    // 1) tokenize + decode prompt
    std::vector<llama_token> toks(prompt.size() + 64);
    int n_tok = llama_tokenize(
        vocab, prompt.c_str(), (int)prompt.size(),
        toks.data(), (int)toks.size(),
        true,  // add_special
        true   // parse_special
    );
    if (n_tok < 0) throw std::runtime_error("llama_tokenize failed");
    toks.resize(n_tok);

    {
        llama_batch b = llama_batch_get_one(toks.data(), (int)toks.size());
        if (llama_decode(ctx, b) != 0) throw std::runtime_error("llama_decode(prompt) failed");
    }

    // 2) sampler
    llama_sampler_chain_params chain_params = llama_sampler_chain_default_params();
    llama_sampler* sampler = llama_sampler_chain_init(chain_params);
    if (!sampler) throw std::runtime_error("sampler init failed");

    llama_sampler_chain_add(sampler, llama_sampler_init_temp(temp));
    llama_sampler_chain_add(sampler, llama_sampler_init_top_p(top_p, 1));
    llama_sampler_chain_add(sampler, llama_sampler_init_penalties(
        64,               // last_n
        repeat_penalty,   // repeat
        0.0f,             // freq
        0.0f              // presence
    ));
    llama_sampler_chain_add(sampler, llama_sampler_init_dist(seed));

    // 3) streaming + détection fin JSON
    std::string json_out;
    json_out.reserve(16 * 1024);

    bool started = false;  // on a vu le premier '{'
    bool in_string = false;
    bool escape = false;
    int depth = 0;

    for (int i = 0; i < max_new_tokens; ++i) {
        llama_token tok = llama_sampler_sample(sampler, ctx, -1);
        llama_sampler_accept(sampler, tok);

        if (tok == llama_vocab_eos(vocab)) break;

        std::string piece = token_piece(vocab, tok);
        if (piece.empty()) {
            llama_batch b = llama_batch_get_one(&tok, 1);
            if (llama_decode(ctx, b) != 0) { llama_sampler_free(sampler); throw std::runtime_error("decode failed"); }
            continue;
        }

        // Parcours char par char pour compter les accolades correctement
        for (char c : piece) {
            if (!started) {
                if (c == '{') {
                    started = true;
                    depth = 1;
                    json_out.push_back(c);
                }
                continue; // ignore tout avant le JSON
            }

            // started == true
            json_out.push_back(c);

            if (in_string) {
                if (escape) {
                    escape = false;
                }
                else if (c == '\\') {
                    escape = true;
                }
                else if (c == '"') {
                    in_string = false;
                }
                continue;
            }
            else {
                if (c == '"') {
                    in_string = true;
                    continue;
                }
                if (c == '{') depth++;
                else if (c == '}') depth--;

                if (depth == 0) {
                    // JSON complet !
                    llama_sampler_free(sampler);
                    return json_out;
                }
            }
        }

        // decode token pour continuer
        llama_batch b = llama_batch_get_one(&tok, 1);
        if (llama_decode(ctx, b) != 0) {
            llama_sampler_free(sampler);
            throw std::runtime_error("llama_decode(token) failed");
        }
    }

    llama_sampler_free(sampler);

    if (!started) throw std::runtime_error("No JSON object started (no '{' found)");
    throw std::runtime_error("JSON not completed before max_new_tokens");
}