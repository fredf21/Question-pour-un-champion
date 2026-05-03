#pragma once
#include <sfml/Network.hpp>
#include <functional>
#include <unordered_map>
#include <vector>
#include <string>
#include <memory>
#include "NoCopyableAndNoMovable.h"
#include "JSONUtils.h"

class Server : private NoCopyableAndNoMovable
{
	public:
	using ClientID = unsigned int;

	struct ClientInfo {
		ClientID id{};
		sf::IpAddress address{};
		unsigned short remotePort{};
	};

	Server() = default;
	~Server() { this->stop(); };

	std::function<void(const ClientInfo&)> onConnect;
	std::function<void(const ClientInfo&)> onDisconnect;
	// raw = message brut, json = si parsing OK (sinon nullopt)
	std::function<void(const ClientInfo&,
		const std::string& raw,
		const std::optional<JSONUtils>& json)> onMessage;

	bool start(unsigned short port = 54000);
	void stop();
	bool sendMessage(ClientID clientID, const std::string& message);
	bool isRunning() const { return m_running; }

	std::vector<ClientInfo> clients() const;
	void disconnect(ClientID id);

	void poll(sf::Time timeout = sf::milliseconds(0));
	void broadCast(const std::string& message);

	private:

	void acceptClients();
	void receiveMessages();
	void pushParsedMessage(const ClientInfo& client, const std::string& rawMessage);
	sf::TcpListener m_listener;
	ClientID m_nextClientID { 1 };
	sf::SocketSelector m_selector;
	unsigned short m_port{ 0 };

	bool m_running{ false };

	struct Client {
		ClientInfo info;
		std::unique_ptr<sf::TcpSocket> socket;
	};
	std::unordered_map<ClientID, Client> m_clients;
	std::vector<ClientID> m_toRemove;

};

