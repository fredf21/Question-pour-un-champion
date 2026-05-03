/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#pragma once

#include "Scene.h"

class UIScene : public Scene
{
public:

	UIScene(Game* game);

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
	Text* m_scoreText{ nullptr };
	Text* m_opposantScoreText{ nullptr };
	Text* m_timerText{ nullptr };
	void getavatarImg(std::string avatar, Image*& avatarImg);
	std::string m_avatarKey;
	Image* m_avatarImg{ nullptr };
	std::string m_opposantAvatarKey;
	Image* m_opposantAvatarImg{ nullptr };
	void networkGameplay();
	void soloGameplay();

	enum class M_GAMEMODE {
		NETWORKING,
		SOLO
	};
	M_GAMEMODE m_gameMode;

};
