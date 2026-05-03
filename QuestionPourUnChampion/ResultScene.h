/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#pragma once

#include "Scene.h"
#include "NetworkSystemCtx.h"

class ResultScene : public Scene
{
public:

	ResultScene(Game* game);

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
	std::optional<bool> m_winkey;
	std::optional<bool> m_equalkey;
	int m_score;
	int m_opposantScore;
	NetworkSystemCtx* m_networkCtx{ nullptr };
	enum class M_GAMEMODE {
		NETWORKING,
		SOLO
	};
	M_GAMEMODE m_gameMode;
	BaseSound* winSound{ nullptr };
	BaseSound* loseSound{ nullptr };
	Text* winText { nullptr };
	Text* resultText { nullptr };

	void networkGameplay();
	void soloGameplay();
};
