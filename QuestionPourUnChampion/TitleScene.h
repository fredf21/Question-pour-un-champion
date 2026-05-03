/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#pragma once

#include "Scene.h"

class TitleScene : public Scene
{
public:

	TitleScene(Game* game);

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
	RectangleShape* m_soloRect{ nullptr };
	RectangleShape* m_netRect{ nullptr };
	RectangleShape* m_joinRect{ nullptr };

	Image* m_soloImg{ nullptr };
	Image* m_netImg{ nullptr };
	Image* m_joinImg{ nullptr };
	Image* m_bg{ nullptr };

	Image* m_av1Img{ nullptr };
	Image* m_av2Img{ nullptr };
	Image* m_av3Img{ nullptr };
	Image* m_av4Img{ nullptr };
	Image* m_av5Img{ nullptr };
	Image* m_av6Img{ nullptr };
	Image* m_av7Img{ nullptr };

	RectangleShape* m_av1Rect{ nullptr }; 
	RectangleShape* m_av2Rect{ nullptr };
	RectangleShape* m_av3Rect{ nullptr };
	RectangleShape* m_av4Rect{ nullptr };
	RectangleShape* m_av5Rect{ nullptr };
	RectangleShape* m_av6Rect{ nullptr };
	RectangleShape* m_av7Rect{ nullptr };

	Text* avatarTxt{ nullptr };
	BaseSound* qupcSound{ nullptr };

	std::unordered_map<std::string, RectangleShape*> m_avatarListMap;
	std::string m_avatarKey = "av1";
	void imgRectangle(RectangleShape*& shape, Image* img, std::string key = "");
	void createImgClickEvent();
	void createObject();
	void initialAvatar();
};
