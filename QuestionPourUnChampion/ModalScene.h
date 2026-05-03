/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#pragma once

#include "Scene.h"
#include "NetworkSystemCtx.h"
class ModalScene : public Scene
{
public:

	ModalScene(Game* game);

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

	RectangleShape* m_ipTextBox{nullptr};
	RectangleShape* m_portTextBox{ nullptr };
	RectangleShape* m_panel{ nullptr };
	RectangleShape* m_okBtn{ nullptr };

	Text* m_titleText{ nullptr };
	Text* m_ipText{ nullptr };
	Text* m_portText{ nullptr };
	Text* m_okBtnText{ nullptr };
	
	std::string m_ipResultext = "";
	std::string m_portResultext = "";
	bool m_isIpSelected = false;
	bool m_isPortSelected = false;
	std::string m_gameplayKey = "";

	void drawNetObject();

	void setNetworkParam();

	void switchToNextScene();
};
