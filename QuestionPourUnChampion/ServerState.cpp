#include <iostream> // Add this include at the top of the file

#include "ServerState.h"

bool ServerState::start(const sf::IpAddress addr, unsigned short port)
{

	//sf::IpAddress bindAddr = sf::IpAddress::IpAddress(10, 97, 96, 12);
	if (m_listener.listen(port, addr) != sf::Socket::Done) {
		return false;
	}
	this->m_listener.setBlocking(false);
	this->m_selector.clear();
	this->m_selector.add(m_listener);
	this->m_running = true;
	this->m_port = port;
	return true;
}

bool ServerState::stop()
{

	if (!this->m_running) return true;

	for (auto& [id, c] : this->m_clients) {
		(void)id;
		m_selector.remove(*c.socket);
		c.socket->disconnect();
	}
	this->m_clients.clear();

	this->m_selector.remove(m_listener);
	this->m_listener.close();

	this->m_running = false;
	this->m_port = 0;
	return m_running == false;
}

bool ServerState::send(const std::string& msg, ClientID clientID)
{
	if (clientID == ClientID{}) {
		this->broadCast(msg); // clientID 0 is reserved for broadcast
	}
	auto it = this->m_clients.find(clientID);
	if (it == this->m_clients.end()) return false;
	if (!it->second.socket) return false;
	sf::Packet packet;
	packet << msg;
	return it->second.socket->send(packet) == sf::Socket::Done;
}

void ServerState::setAvatarKey(const std::string& key)
{
	this->m_avatarKey = key;
}

std::string ServerState::getAvatarKey()
{
	return this->m_avatarKey;
}

std::vector<ServerState::ClientInfo> ServerState::clients() const
{
	std::vector<ClientInfo> out;
	out.reserve(m_clients.size());

	for (auto const& [id, c] : this->m_clients) {
		(void)id;
		out.push_back(c.info);
	}
	return out;
}

void ServerState::disconnect(ClientID id)
{
	auto it = this->m_clients.find(id);
	if (it == this->m_clients.end()) return;

	if (this->onDisconnect) this->onDisconnect(it->second.info);

	this->m_selector.remove(*it->second.socket);
	it->second.socket->disconnect();
	this->m_clients.erase(it);
}

void ServerState::poll(sf::Time timeout)
{
	if (!this->m_running) return;
	if (!this->m_selector.wait(sf::milliseconds(1)))
		return;

	// Si le listener est pret alors on prend les nouvelles connexions
	if (this->m_selector.isReady(this->m_listener)) {
		this->acceptClients();
	}
	this->receive();
}

void ServerState::broadCast(const std::string& message)
{
	sf::Packet packet;
	packet << message;
	bool isSend = true;
	for (auto& [id, c] : this->m_clients) {
		(void)id;
		if (c.socket) {
			sf::Socket::Status status = c.socket->send(packet);
			//std::cout << "Sent message: " << message << ", status: " << status << " client id" << id <<"........................."<< "\n";
		}
	}
}

void ServerState::acceptClients()
{
	while (true) {
		auto sock = std::make_unique<sf::TcpSocket>();
		sock->setBlocking(false);
		//std::cout << "Accepting new client...\n";
		auto st = this->m_listener.accept(*sock);
		if (st == sf::Socket::NotReady) return;
		if (st != sf::Socket::Done) return;

		ClientID id = this->m_nextClientID++;

		Client c;
		c.info.id = id;
		c.info.address = sock->getRemoteAddress();
		c.info.remotePort = sock->getRemotePort();
		c.socket = std::move(sock);

		this->m_selector.add(*c.socket);
		this->m_clients.emplace(id, std::move(c));

		if (this->onConnect) this->onConnect(this->m_clients.at(id).info);
	}
}

void ServerState::receive()
{
	this->m_toRemove.clear();
	this->m_toRemove.reserve(this->m_clients.size());

	for (auto& [id, c] : m_clients) {
		if (!m_selector.isReady(*c.socket))
			continue;

		while (true) {
			sf::Packet packet;
			auto st = c.socket->receive(packet);

			if (st == sf::Socket::Done) {
				std::string raw;
				packet >> raw;
				if (!raw.empty()) {
					this->pushParsedMessage(c.info, raw);
				}
				continue;
			}

			if (st == sf::Socket::NotReady) break;

			if (st == sf::Socket::Disconnected) {
				m_toRemove.push_back(id);
				break;
			}
			break; // Error
		}
	}
	for (auto id : m_toRemove) {
		this->disconnect(id);
	}
}
void ServerState::pushParsedMessage(const ClientInfo& info, const std::string& raw) {
	if (!this->onMessage) return;

	std::optional<JSONUtils> parsed;
	try {
		parsed = JSONUtils::parse(raw);
	}
	catch (...) {
		parsed = std::nullopt;
	}
	this->onMessage(info, raw, parsed);
}

bool ServerState::isConnected() const
{
	return this->m_running == true;;
}

bool ServerState::canBroadcast() const
{
	return true;
}

bool ServerState::isServer() const
{
	return true;
}
