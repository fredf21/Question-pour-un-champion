/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#pragma once

#include "Scene.h"
#include "NetworkSystemCtx.h"
#include <future>

class RoomScene : public Scene
{
public:

	RoomScene(Game* game);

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

	Image* m_avatarImg{ nullptr };
	Image* m_opposantAvatarImg{ nullptr };
	Image* m_bg{ nullptr };
	Image* m_btnPretImg{ nullptr };
	RectangleShape* m_btnPretRect{ nullptr };
	bool m_clientConnected = false;
	std::string avatarKey = "";
	std::string gameplayKey = "";
	std::string opposantAvatar = "";
	std::optional<bool> isConnected;
	std::optional<bool> isStarted;
	bool isAlreadyConnected = false;
	Text* resultText{ nullptr };
	bool modalSceneIsRunning = false;
	NetworkSystemCtx* m_networkCtx{ nullptr };
	std::future<bool> m_connectFuture;
	std::future<bool> m_startFuture;
	sf::Time m_startServerSide = sf::seconds(0);


	RectangleShape* m_retryRect{ nullptr };
	Text* m_retryText{ nullptr };
	bool showRetry = false;
	void getavatarImg(std::string avatar, Image* &avatarImg);
	void createObject();
	void setNetworkMessage();
	int passageCount = 0;
	void drawRetry();
	void registryEvents();
	void createInit();
};
