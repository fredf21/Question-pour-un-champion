#pragma once
#include "INetworkState.h"
#include "Server.h"
class ServerState : public INetworkState, public sf::NonCopyable
{
public:
	ServerState() = default;
	~ServerState() {
		this->stop();
	};
	std::function<void(const ClientInfo&)> onConnect;
	std::function<void(const ClientInfo&)> onDisconnect;

	// raw = message brut, json = si parsing OK (sinon nullopt)
	std::function<void(const ClientInfo& c,
		const std::string& raw,
		const std::optional<JSONUtils>& json)> onMessage;

	// Inherited via INetworkState///////////////////////////////////////////////////
	bool isConnected() const override;
	bool canBroadcast() const override;
	bool isServer() const override;
	bool start(const sf::IpAddress addr, unsigned short port = 54000) override;
	bool stop() override;
	bool send(const std::string& msg, ClientID id = {})  override;
	void setAvatarKey(const std::string& key) override;
	std::string getAvatarKey() override;
	/////////////////////////////////////////////////////////////////////////////////

	unsigned short Port() const override { return m_port; }
	bool isRunning() const { return m_running; }


	std::vector<ClientInfo> clients() const;
	void disconnect(ClientID id);

	void poll(sf::Time timeout = sf::milliseconds(0));
	void broadCast(const std::string& message);
	//void setServerListener(bool listenerTrigger);

private:

	void acceptClients();
	void receive() override;
	void pushParsedMessage(const ClientInfo& client, const std::string& rawMessage);
	sf::TcpListener m_listener;
	ClientID m_nextClientID{ 1 };
	sf::SocketSelector m_selector;
	unsigned short m_port{ 0 };

	bool m_running{ false };

	struct Client {
		ClientInfo info;
		std::unique_ptr<sf::TcpSocket> socket;
	};
	std::unordered_map<ClientID, Client> m_clients;
	std::vector<ClientID> m_toRemove;

	std::string m_avatarKey;
};

