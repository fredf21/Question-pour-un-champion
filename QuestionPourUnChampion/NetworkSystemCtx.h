#pragma once
#include <SFML/System.hpp>
#include <any>
#include <SFML/Network.hpp>
#include "INetworkState.h"
#include "ServerState.h"
#include "ClientState.h"
#include "scene.h"
enum class Mode {
	None,
	Host,
	Client
};
class NetworkSystemCtx : public sf::NonCopyable
{
public:

	static NetworkSystemCtx& instance()
	{
		static NetworkSystemCtx instance;
		return instance;
	}
	using ServerMessage = std::function<void(unsigned int clientId,
		const std::string& raw,
		const std::optional<JSONUtils>& json)>;

	using ClientMessage = std::function<void(const std::string& raw, const std::optional<JSONUtils>& json)>;

	void setServerOnMessage(ServerMessage sm) { m_serverOnMessage = std::move(sm); }
	void setClientOnMessage(ClientMessage cm) { m_clientOnMessage = std::move(cm); }
	void shutdown();              // stop + clear events
	void poll();
	bool send(std::any data, unsigned int clientID = 0);
	// Mode
	bool host(const sf::IpAddress addr, unsigned short port, std::string topic);
	bool join(const sf::IpAddress& hostIp, unsigned short port);
	bool isHosting() const { return m_mode == Mode::Host; }
	bool isClient() const { return m_mode == Mode::Client; }
	bool isRunning() const { return m_mode != Mode::None; }
	unsigned short hostingPort() const;
	unsigned int clientId() const;
	void setClientId(unsigned int clientId);
	static bool isInstantiated() {	return s_instantiated;	}
	bool isConnected() const;

	[[nodiscard]] bool connect(const bool& isServer, std::string& avatar, const sf::IpAddress addr, unsigned short port, std::string topic = "");

	INetworkState* getState()
	{
		return m_state.get();
	}
private:
	NetworkSystemCtx() { s_instantiated = true; }
	~NetworkSystemCtx() = default;
	std::unique_ptr<INetworkState> m_state;
	Mode m_mode{ Mode::None };
	ServerMessage m_serverOnMessage;
	ClientMessage m_clientOnMessage;
	unsigned int m_clientid{0};
	inline static bool s_instantiated = false;
};

