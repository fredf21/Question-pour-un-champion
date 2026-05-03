#include "NetworkSystemCtx.h"
#include <iostream>

void NetworkSystemCtx::shutdown()
{
	if (this->m_state) this->m_state->stop();
	this->m_state.reset();
	this->m_mode = Mode::None;
}

void NetworkSystemCtx::poll()
{
	if (this->m_state)
		this->m_state->poll();
}

bool NetworkSystemCtx::send(std::any data, unsigned int clientID)
{
	bool isSend = this->m_state->send(std::any_cast<std::string&>(data), clientID);
	return isSend;
}

bool NetworkSystemCtx::host(const sf::IpAddress addr, unsigned short port, std::string topic)
{
	shutdown();

	auto state = std::make_unique<ServerState>();

	state->onMessage = [&](const INetworkState::ClientInfo& c, const std::string& raw, const std::optional<JSONUtils>& json) {
		if (this->m_serverOnMessage) this->m_serverOnMessage(c.id, raw, json);
		};
	state->onConnect = [this, topic](const INetworkState::ClientInfo& c) {
		//std::cout << "Client " << c.id << " connected from " << c.address.toString() << ":" << c.remotePort << "\n";
		this->setClientId(c.id);
		JSONUtils j;
		j["id_request"] = c.id;
		j["topic"] = topic;
		std::string msg = j.dump();
		this->send(msg);
		this->m_clientid = c.id;

		};
	state->onDisconnect = [&](const INetworkState::ClientInfo& c) {
		//std::cout << "Client " << c.id << " disconnected from " << c.address.toString() << ":" << c.remotePort << "\n";
		};
	this->m_state = std::move(state);
	bool resp = m_state->start(addr, port);
	this->m_mode = Mode::Host;
	return resp;
}

bool NetworkSystemCtx::join(const sf::IpAddress& hostIp, unsigned short port)
{
	shutdown();
	auto state = std::make_unique<ClientState>(hostIp, port);
	state->onMessage = [&](const ClientState::Message& message) {
		if (this->m_clientOnMessage) this->m_clientOnMessage(message.raw, message.json);
	};
	this->m_state = std::move(state);
	bool resp = m_state->start(hostIp, port);
	this->m_mode = Mode::Client;
	return resp;
}

unsigned short NetworkSystemCtx::hostingPort() const
{
	return this->m_state->Port();
}

unsigned int NetworkSystemCtx::clientId() const
{
	return this->m_clientid;
}

void NetworkSystemCtx::setClientId(unsigned int clientId)
{
	this->m_clientid = clientId ;
}

bool NetworkSystemCtx::isConnected() const
{
	if(m_state)
		return this->m_state->isConnected();
	return false;
}

bool NetworkSystemCtx::connect(const bool& isServer, std::string& avatar, const sf::IpAddress addr, unsigned short port, std::string topic)
{
	bool resp = false;
	if (isServer) {
		this->shutdown();

		auto state = std::make_unique<ServerState>();
		bool resp = state->start(addr, port);
		if (!resp)
			return false;
		state->setAvatarKey(avatar);
		state->onMessage = [&](const INetworkState::ClientInfo& c, const std::string& raw, const std::optional<JSONUtils>& json) {
			if (this->m_serverOnMessage) this->m_serverOnMessage(c.id, raw, json);
			};
		state->onConnect = [this, topic, avatar](const INetworkState::ClientInfo& c) {
			//std::cout << "Client " << c.id << " connected from " << c.address.toString() << ":" << c.remotePort << "\n";
			this->setClientId(c.id);
			JSONUtils j;
			j["id_request"] = c.id;
			j["topic"] = topic;
			std::string msg = j.dump();
			this->send(msg);
			//std::cout << "Client " << c.id << " connected from " << c.address.toString() << ":" << c.remotePort << "\n";
			this->m_clientid = c.id;
			j["avatar_key"] = avatar;
			std::string avatarKeyDump = j.dump();
			this->send(avatarKeyDump, c.id);
			};
		state->onDisconnect = [&](const INetworkState::ClientInfo& c) {
			//std::cout << "Client " << c.id << " disconnected from " << c.address.toString() << ":" << c.remotePort << "\n";
			};
		this->m_state = std::move(state);
		this->m_mode = Mode::Host;
		return resp;
	}

	else {
		this->shutdown();
		auto state = std::make_unique<ClientState>(addr, port);
		state->setAvatarKey(avatar);
		state->onMessage = [&](const ClientState::Message& message) {
			if (this->m_clientOnMessage) this->m_clientOnMessage(message.raw, message.json);
			};
		state->onConnect = [this](const std::string avatarKey) {
				JSONUtils j;
				j["avatar_key"] = avatarKey;
				std::string avatarKeyDump = j.dump();
				this->send(avatarKeyDump);
			};
		this->m_state = std::move(state);
		bool resp = m_state->start(addr, port);
		this->m_mode = Mode::Client;
		return resp;
	}
}

