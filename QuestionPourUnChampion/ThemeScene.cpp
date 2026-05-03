/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#include "ThemeScene.h"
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

ThemeScene::ThemeScene(Game* game)
	: Scene(game, SceneSettingsConfig())
{
}

void ThemeScene::init(std::any sceneData)
{
}

void ThemeScene::preload()
{
	this->load.image("info", "assets/themeSceneImg/info.png");
	this->load.image("scie", "assets/themeSceneImg/science.png");
	this->load.image("cult", "assets/themeSceneImg/culture.png");
	this->load.image("prog", "assets/themeSceneImg/programmation.png");
	this->load.image("valid", "assets/themeSceneImg/btn_valider.png");
	this->load.json("quiz", "data/questiontest.json");

	this->load.image("bg", "assets/background.png");
	this->load.font("lovely", "assets/Lovely.otf");
}

void ThemeScene::create(std::any sceneData)
{
	this->createImg();
	this->createImgClickEvent();
	this->initilalTheme();
	this->m_welcomeText = this->add.text(1000.f, 50.f, "CHOISISSEZ UN THEME", TextStyleConfig("lovely", 100, FontStyle::Regular, sf::Color::Cyan));
	if (this->registry->has("gameplay-key"))
		this->gameplay_key = this->registry->get<std::string>("gameplay-key");
}

void ThemeScene::update(sf::Time time, sf::Time delta)
{
	if (m_quizGenerationStarted &&
		m_quizFuture.valid() &&
		m_quizFuture.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready){

		this->m_themeQuiz = this->m_quizFuture.get();
		this->scene.stop("loading-scene", std::any());
		this->m_quizGenerationStarted = false;

		if (!this->m_themeQuiz.empty()) {
			registry->set("quiz-key", this->m_themeQuiz);

			if (this->gameplay_key == "host") {
				this->scene.start("room-scene", std::any());
			}
			else {
				this->scene.start("game-scene", std::any());
				this->scene.start("ui-scene", std::any());

			}
		}
	}
}

void ThemeScene::imgRectangle(RectangleShape* &shape, Image* img, std::string key)
{
	sf::Vector2f topleft = img->bounds.getTopLeft(true);
	shape = this->add.rectangle(topleft.x, topleft.y, img->size.getWidth(), img->size.getHeight(), sf::Color::Transparent);
	shape->origin = { 0.f, 0.f };
	shape->scale = {img->scale.get()};
	this->m_themeContainer->add(shape);
	this->m_themeContainer->add(img);
	shape->depth.setToTop();
	shape->setInteractive(InteractiveConfig());
	if (key != "") {
		this->m_themeListMap[key] = shape;
	}
}

void ThemeScene::createImg()
{
	this->m_bg = this->add.image(0.f, 0.f, "bg");
	this->m_infoImg = this->add.image(0.f, 0.f, "info");
	this->m_progImg = this->add.image(600.f, -4.f, "prog");
	this->m_cultImg = this->add.image(-10.f, 300.f, "cult");
	this->m_scieImg = this->add.image(600.f, 303.f, "scie");
	this->m_validerImg = this->add.image(500.f, 600.f, "valid");


	this->m_infoImg->origin = { 0.f, 0.f };
	this->m_progImg->origin = { 0.f, 0.f };
	this->m_cultImg->origin = { 0.f, 0.f };
	this->m_scieImg->origin = { 0.f, 0.f };
	this->m_bg->origin = { 0.f, 0.f };

	this->m_infoImg->displaySize = { 400.f, 200.f };
	this->m_progImg->displaySize = { 390.f, 215.f };
	this->m_cultImg->displaySize = { 410.f, 200.f };
	this->m_scieImg->displaySize = { 405.f, 200.f };
	this->m_validerImg->displaySize = { 400.f, 100.f };

	this->m_themeContainer = this->add.container(500.f, 200.f);
	this->m_bg->displaySize = { 2048.f, 1024.f };

	this->imgRectangle(this->m_infoRect, this->m_infoImg, "INFORMATIQUE");
	this->imgRectangle(this->m_progRect, this->m_progImg, "PROGRAMMATION");
	this->imgRectangle(this->m_cultRect, this->m_cultImg, "CULTURE");
	this->imgRectangle(this->m_scieRect, this->m_scieImg, "SCIENCE");
	this->imgRectangle(this->m_validRect, this->m_validerImg);
}

void ThemeScene::createImgClickEvent()
{
	this->m_infoRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event){
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_infoRect->setStrokeStyle(5.f, sf::Color::Red);
		this->m_progRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_cultRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_scieRect->setStrokeStyle(0.f, sf::Color::Red);
		for (const auto& [key, value] : this->m_themeListMap)
		{
			if (value == this->m_infoRect) {
				this->m_theme = key;
			}
		}

	});
	this->m_progRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_infoRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_progRect->setStrokeStyle(5.f, sf::Color::Red);
		this->m_cultRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_scieRect->setStrokeStyle(0.f, sf::Color::Red);
		for (const auto& [key, value] : this->m_themeListMap)
		{
			if (value == this->m_progRect) {
				this->m_theme = key;
			}
		}

	});
	this->m_cultRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_infoRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_progRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_cultRect->setStrokeStyle(5.f, sf::Color::Red);
		this->m_scieRect->setStrokeStyle(0.f, sf::Color::Red);
		for (const auto& [key, value] : this->m_themeListMap)
		{
			if (value == this->m_cultRect) {
				this->m_theme = key;
			}
		}

	});
	this->m_scieRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		this->m_infoRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_progRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_cultRect->setStrokeStyle(0.f, sf::Color::Red);
		this->m_scieRect->setStrokeStyle(5.f, sf::Color::Red);
		for (const auto& [key, value] : this->m_themeListMap)
		{
			if (value == this->m_scieRect) {
				this->m_theme = key;
			}
		}

	});
	this->m_validRect->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();

		// Évite de relancer plusieurs générations si l'utilisateur clique plusieurs fois
		if (m_quizGenerationStarted) {
			return;
		}
		
		this->m_quizGenerationStarted = true;
		this->m_welcomeText->setText("");
		this->scene.run("loading-scene", std::any());
		// Je copie le theme car comme le UI n est plus bloque si l utilisateur clique sur un autre theme ca peut changer
		// la valeur du theme donc du topic dans la generation du quiz
		std::string themeCopy = this->m_theme;
		this->m_quizFuture = std::async(std::launch::async, [this, themeCopy](){
			//llama_backend_init();
			llama_backend_init();
			llama_model_params params = llama_model_default_params();
			llama_model* model = llama_model_load_from_file("assets/models/qwen3-4b-q4_k_m.gguf", params);

			if (!model) {
				llama_backend_free();
				return std::string("");
			}

			//Créer le contexte
			llama_context_params ctx_params = llama_context_default_params();
			ctx_params.n_ctx = 4096;
			llama_context* ctx = llama_init_from_model(model, ctx_params);
			if (!ctx) {
				llama_model_free(model);
				llama_backend_free();
				return std::string("");
			}
			//Générer le quiz JSON avec un topic dynamique
			std::string quiz;
			llmaGenerateTopic(model, ctx, themeCopy, quiz);

			llama_free(ctx);
			llama_model_free(model);
			llama_backend_free();
			return quiz; // On retourne le quiz qui sera stocke dans m_themeQuiz
		});
	});
}

void ThemeScene::initilalTheme()
{
	this->m_infoRect->setStrokeStyle(5.f, sf::Color::Red);
	this->m_progRect->setStrokeStyle(0.f, sf::Color::Red);
	this->m_cultRect->setStrokeStyle(0.f, sf::Color::Red);
	this->m_scieRect->setStrokeStyle(0.f, sf::Color::Red);
}

void ThemeScene::llmaGenerateTopic(llama_model* model, llama_context* ctx, const std::string& topic, std::string& themeQuiz)
{
	if (!model) {
		std::cout << "Failed to load model\n";
		return;
	}

	if (!ctx) {
		std::cout << "Erreur creation context\n";
		return;
	}
	try
	{
		themeQuiz = generate_json_quiz_v2(ctx, model, topic);

		std::cout << "JSON GENERE:\n" << themeQuiz << "\n";
	}
	catch (const std::exception& e)
	{
		std::cout << "Erreur: " << e.what() << "\n";
	}    std::cout << "Model loaded OK\n";
}
