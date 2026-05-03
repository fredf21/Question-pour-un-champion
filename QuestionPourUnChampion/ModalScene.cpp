/**
	Copyright © 2026 CCNB. Tous droits réservés.

	Utilisation autorisée aux étudiants du CCNB pendant leur période d'études, à des fins pédagogiques.
	Après les études, conservation d'une copie pour consultation et portfolio uniquement, sans droit de réutilisation.
	Voir le fichier LICENSE pour plus d'informations.
*/
#include "ModalScene.h"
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

ModalScene::ModalScene(Game* game)
	: Scene(game, SceneSettingsConfig())
{
}

void ModalScene::init(std::any sceneData)
{

}

void ModalScene::preload()
{
	this->load.font("lovely", "assets/Lovely.otf");

}

void ModalScene::create(std::any sceneData)
{
	if (this->registry->has(std::string("gameplay-key"))) {
		this->m_gameplayKey = this->registry->get<std::string>(std::string("gameplay-key"));
		this->registry->set("ip_address-key", std::string(""));
		this->registry->set("port-key", std::string(""));
		this->registry->set("can-connect-key", false);
	}

	this->drawNetObject();
	this->setNetworkParam();
	
}

void ModalScene::update(sf::Time time, sf::Time delta)
{

}

void ModalScene::drawNetObject()
{
	float rectWidth = 500.f;
	float rectHeight = 500.f;
	float centerX = (2048 - rectWidth) / 2.f;
	float centerY = (1024 - rectHeight) / 2.f;

	this->m_panel = this->add.rectangle(0, 0, rectWidth, rectHeight, sf::Color::Black);
	this->m_panel->setStrokeStyle(3.f, sf::Color::Red);
	this->m_panel->origin = { 0.f, 0.f };
	this->m_panel->position = { centerX , centerY };

	this->m_titleText = this->add.text((2048 - 15.f) / 2.f, (1024 - 420.f) / 2.f, "Entrez une adresse IP", TextStyleConfig("lovely", 20, FontStyle::Regular, sf::Color::Cyan));
	this->m_titleText = this->add.text((2048 - 15.f) / 2.f, (1024 - 370.f) / 2.f, "Separez les octets par des points", TextStyleConfig("lovely", 20, FontStyle::Regular, sf::Color::Cyan));

	this->m_titleText = this->add.text((2048 - 15.f) / 2.f, ((1024 - 150.f) / 2.f), "Entrez un port pour etre join si vous etes serveur", TextStyleConfig("lovely", 20, FontStyle::Regular, sf::Color::Cyan));
	this->m_titleText = this->add.text((2048 - 15.f) / 2.f, ((1024 - 100.f) / 2.f) , "ou pour joindre si vous etes client", TextStyleConfig("lovely", 20, FontStyle::Regular, sf::Color::Cyan));

	this->m_ipTextBox = this->add.rectangle(0, 0, 300.f, 50.f, sf::Color::White);
	this->m_ipTextBox->origin = { 0.f, 0.f };
	this->m_ipTextBox->position = { (2048 - 300.f) / 2.f , (1024 - 340.f) / 2.f };
	this->m_ipTextBox->setInteractive(InteractiveConfig());
	this->m_ipText = this->add.text(2048 / 2.f, (1024 - 285.f) / 2.f, "", TextStyleConfig("lovely", 30, FontStyle::Regular, sf::Color::Black));
	this->m_ipText->origin = { 0.5f, 0.5f };
	if (this->registry->has("ip_adress-key"))
		this->m_ipText->setText(this->registry->get<std::string>("ip_adress-key"));

	this->m_portTextBox = this->add.rectangle(0, 0, 300.f, 50.f, sf::Color::White);
	this->m_portTextBox->origin = { 0.f, 0.f };
	this->m_portTextBox->position = { (2048 - 300.f) / 2.f , ((1024 - 50.f) / 2.f)};
	this->m_portTextBox->setInteractive(InteractiveConfig());
	this->m_portText = this->add.text(2048 / 2.f, 1024 / 2.f, "", TextStyleConfig("lovely", 30, FontStyle::Regular, sf::Color::Black));
	this->m_portText->origin = { 0.5f, 0.5f };
	if (this->registry->has("port-key"))
		this->m_portText->setText(this->registry->get<std::string>("port-key"));

	this->m_okBtn = this->add.rectangle(0, 0, 300.f, 50.f, sf::Color::Red);
	this->m_okBtn->origin = { 0.f, 0.f };
	this->m_okBtn->position = { (2048 - 300.f) / 2.f , ((1024 - 50.f) / 2.f) + 100.f };
	this->m_okBtn->setInteractive(InteractiveConfig());

	this->m_okBtnText = this->add.text(0, 0, "SE CONNECTER", TextStyleConfig("lovely", 40, FontStyle::Regular, sf::Color::White));
	this->m_okBtnText->origin = { 0.5f, 0.f };
	this->m_okBtnText->position = { 2048.f / 2.f , ((1024 - 50.f) / 2.f) + 110.f };
	this->switchToNextScene();

}

void ModalScene::setNetworkParam()
{
	Key* zeroKey = this->input.keyboard.addKey(Key::KeyCodeType::Num0, true, false);
	Key* oneKey = this->input.keyboard.addKey(Key::KeyCodeType::Num1, true, false);
	Key* twoKey = this->input.keyboard.addKey(Key::KeyCodeType::Num2, true, false);
	Key* threeKey = this->input.keyboard.addKey(Key::KeyCodeType::Num3, true, false);
	Key* fourKey = this->input.keyboard.addKey(Key::KeyCodeType::Num4, true, false);
	Key* fiveKey = this->input.keyboard.addKey(Key::KeyCodeType::Num5, true, false);
	Key* sixKey = this->input.keyboard.addKey(Key::KeyCodeType::Num6, true, false);
	Key* sevenKey = this->input.keyboard.addKey(Key::KeyCodeType::Num7, true, false);
	Key* eightKey = this->input.keyboard.addKey(Key::KeyCodeType::Num8, true, false);
	Key* nineKey = this->input.keyboard.addKey(Key::KeyCodeType::Num9, true, false);


	Key* zeroPadKey = this->input.keyboard.addKey(Key::KeyCodeType::Numpad0, true, false);
	Key* onePadKey = this->input.keyboard.addKey(Key::KeyCodeType::Numpad1, true, false);
	Key* twoPadKey = this->input.keyboard.addKey(Key::KeyCodeType::Numpad2, true, false);
	Key* threePadKey = this->input.keyboard.addKey(Key::KeyCodeType::Numpad3, true, false);
	Key* fourPadKey = this->input.keyboard.addKey(Key::KeyCodeType::Numpad4, true, false);
	Key* fivePadKey = this->input.keyboard.addKey(Key::KeyCodeType::Numpad5, true, false);
	Key* sixPadKey = this->input.keyboard.addKey(Key::KeyCodeType::Numpad6, true, false);
	Key* sevenPadKey = this->input.keyboard.addKey(Key::KeyCodeType::Numpad7, true, false);
	Key* eightPadKey = this->input.keyboard.addKey(Key::KeyCodeType::Numpad8, true, false);
	Key* ninePadKey = this->input.keyboard.addKey(Key::KeyCodeType::Numpad9, true, false);

	Key* dotKey = this->input.keyboard.addKey(Key::KeyCodeType::Period, true, false);
	Key* backKey = this->input.keyboard.addKey(Key::KeyCodeType::Backspace, true, false);

	this->events.on(SceneEventType::CHANGE_DATA, [this](const Event<SceneEventType>& event)
		{
			ChangeDataEventData<Scene> eventData = event.getDataAs<ChangeDataEventData<Scene>>();

			Scene* parent = eventData.parent;
			std::string key = eventData.key;

			if (key == "ip-data")
			{
				std::string value = eventData.getValueAs<std::string>();
				this->m_ipText->setText(value);
				//float previousValue = eventData.getPreviousValueAs<float>();

			}
			if (key == "port-data")
			{
				std::string value = eventData.getValueAs<std::string>();
				this->m_portText->setText(value);
				//float previousValue = eventData.getPreviousValueAs<float>();

			}
		});

	this->m_ipTextBox->events.on(GameObjectEventType::GAMEOBJECT_POINTER_OVER, [this](const Event<GameObjectEventType>& event)
		{
			this->m_isIpSelected = true;
			this->m_isPortSelected = false;
			this->m_portTextBox->setFillStyle(sf::Color(128, 128, 128));
			this->m_ipTextBox->setFillStyle(sf::Color::White);

		});
	this->m_portTextBox->events.on(GameObjectEventType::GAMEOBJECT_POINTER_OVER, [this](const Event<GameObjectEventType>& event)
		{
			this->m_isIpSelected = false;
			this->m_isPortSelected = true;
			this->m_portTextBox->setFillStyle(sf::Color::White);
			this->m_ipTextBox->setFillStyle(sf::Color(128, 128, 128));

		});

	zeroKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if(this->m_isIpSelected){ 
				this->m_ipResultext = this->m_ipResultext + "0";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "0";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	oneKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "1";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "1";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	twoKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "2";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "2";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	threeKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "3";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "3";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	fourKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "4";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "4";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	fiveKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "5";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "5";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	sixKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "6";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "6";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	sevenKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "7";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "7";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	eightKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "8";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "8";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	nineKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "9";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "9";
				this->data.set("port-data", this->m_portResultext);
			}
		});


	zeroPadKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "0";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "0";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	onePadKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "1";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "1";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	twoPadKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "2";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "2";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	threePadKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "3";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "3";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	fourPadKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "4";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "4";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	fivePadKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "5";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "5";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	sixPadKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "6";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "6";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	sevenPadKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "7";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "7";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	eightPadKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "8";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "8";
				this->data.set("port-data", this->m_portResultext);
			}
		});
	ninePadKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + "9";
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				this->m_portResultext = this->m_portResultext + "9";
				this->data.set("port-data", this->m_portResultext);
			}
		});

	dotKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				this->m_ipResultext = this->m_ipResultext + ".";
				this->data.set("ip-data", this->m_ipResultext);
			}
		});
	backKey->events.on(KeyEventType::DOWN, [this](const Event<KeyEventType>& event)
		{
			KeyboardKeyEventData eventData = event.getDataAs<KeyboardKeyEventData>();

			KeyboardEvent::KeyCodeType keyCode = eventData.event.keyCode;
			if (this->m_isIpSelected) {
				if(this->m_ipResultext.size()!=0)
					this->m_ipResultext.pop_back();
				this->data.set("ip-data", this->m_ipResultext);
			}
			if (this->m_isPortSelected) {
				if (this->m_portResultext.size() != 0)
					this->m_portResultext.pop_back();
				this->data.set("port-data", this->m_portResultext);
			}
		});
}

void ModalScene::switchToNextScene()
{
	this->m_okBtn->events.on(GameObjectEventType::GAMEOBJECT_POINTER_UP, [this](const Event<GameObjectEventType>& event) {
		GameObjectPointerLocalEventData eventData = event.getDataAs<GameObjectPointerLocalEventData>();
		if (this->m_ipResultext != "" && this->m_portResultext != "") {
			this->registry->set("ip_address-key", this->m_ipResultext);
			this->registry->set("port-key", this->m_portResultext);
			this->registry->set("can-connect-key", true);
			this->m_ipResultext = "";
			this->m_portResultext = "";
			if (this->data.has("ip-data")) this->data.remove("ip-data");
			if (this->data.has("port-data")) this->data.remove("port-data");

		}
		else {
			if (this->registry->has("in-room-scene")) {
				if (this->registry->get<bool>("in-room-scene")) {
					this->registry->set("can-show-retry", true);
				}
			}
		}
			

		this->scene.stop("modal-scene", std::any());
	});
}
