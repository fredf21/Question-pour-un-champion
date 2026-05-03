/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#pragma once

#include "Scene.h"
#include "LLmUtils.h"
#include "llama.h"
#include "NetworkSystemCtx.h"
#include <future>

class ThemeScene : public Scene
{
public:

	ThemeScene(Game* game);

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

	std::vector<std::string> m_themeName = {"INFORMATIQUE", "PROGRAMMATION", "SCIENCE", "CULTURE"};
	std::vector<Image*> m_themeImage;
	std::unordered_map<std::string, RectangleShape*> m_themeListMap;
	std::string gameplay_key = "";
	Image* m_infoImg{ nullptr };
	Image* m_progImg{ nullptr };
	Image* m_scieImg{ nullptr };
	Image* m_cultImg{ nullptr };
	Image* m_validerImg{ nullptr };
	Container* m_themeContainer;

	Image* m_bg{ nullptr };

	RectangleShape* m_infoRect{ nullptr };
	RectangleShape* m_progRect{ nullptr };
	RectangleShape* m_scieRect{ nullptr };
	RectangleShape* m_cultRect{ nullptr };
	RectangleShape* m_validRect{ nullptr };
	void imgRectangle(RectangleShape*& shape, Image* img, std::string key = "");
	void createImg();
	void createImgClickEvent();
	void initilalTheme();

	Text* m_welcomeText{ nullptr };
	std::string m_theme = "INFORMATIQUE";
	std::string m_themeQuiz = "";
	void llmaGenerateTopic(llama_model* model, llama_context* ctx, const std::string& topic, std::string& themeQuiz);

	std::future<std::string> m_quizFuture;
	bool m_quizGenerationStarted = false;
};
