#include "ClientState.h"
#include <iostream>

bool ClientState::start(const sf::IpAddress addr, unsigned short port)
{
	(void)port;
    (void)addr;
    if (m_connected) return true;

    m_socket.setBlocking(true);
    auto st = m_socket.connect(m_host, m_port, sf::seconds(2));
    if (st != sf::Socket::Done) {
        m_connected = false;
        return m_connected;
    }
    m_socket.setBlocking(false);
    m_selector.clear();
    m_selector.add(m_socket);
    m_connected = true;
    if (this->onConnect) this->onConnect(this->m_avatarKey);
    return m_connected;
}

bool ClientState::stop()
{
    if (!m_connected) return true;

    m_selector.remove(m_socket);
    m_socket.disconnect();
    m_connected = false;
    return m_connected;
}

void ClientState::poll(sf::Time timeout)
{
    if (!m_connected) return;

    if (!m_selector.wait(sf::milliseconds(1)))
        return;

	(void)timeout; // timeout is not used for client, ignore it
    if (m_selector.isReady(m_socket)) {
        receive();
    }
}

bool ClientState::send(const std::string& msg, ClientID id)
{
    if (!m_connected) return false;

	(void)id; // id is not used for client, ignore it

    sf::Packet packet;
    packet << msg;
   sf::Socket::Status status = m_socket.send(packet);
   while (status == sf::Socket::Partial) {
        // En cas d'envoi partiel, on réessaie d'envoyer le reste du message
        status = m_socket.send(packet);
    }
   return status == sf::Socket::Done;
}
void ClientState::receive() {
    // Lire tout ce qui est dispo sans bloquer
    while (true) {
        sf::Packet packet;
        const auto st = m_socket.receive(packet);

        if (st == sf::Socket::Done) {
            std::string raw;
            packet >> raw;
			this->pushParsedMessage(raw);
            continue;
        }

        if (st == sf::Socket::NotReady) {
            break; // plus rien à lire
        }

        if (st == sf::Socket::Disconnected) {
            stop();
            break;
        }

        // erreur générique
        break;
    }
}

void ClientState::pushParsedMessage(const std::string& rawMessage)
{
	if (!this->onMessage) return;
    std::optional<JSONUtils> parsed;
    try {
        parsed = JSONUtils::parse(rawMessage);
    }
    catch (...) {
        parsed = std::nullopt;
    }
	this->onMessage(Message{ rawMessage, std::move(parsed) });
}

bool ClientState::canBroadcast() const
{
    return false;
}

void ClientState::setAvatarKey(const std::string& key)
{
    this->m_avatarKey = key;
}

std::string ClientState::getAvatarKey()
{
    return this->m_avatarKey;
}

bool ClientState::isConnected() const
{
    return m_connected;
}

bool ClientState::isServer() const
{
    return false;
}
