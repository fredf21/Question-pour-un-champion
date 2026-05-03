#pragma once
#include "INetworkState.h"
#include <SFML/Network.hpp>
#include "JSONUtils.h"
#include <deque> 

class ClientState :
    public INetworkState
{
    public:
        explicit ClientState(const sf::IpAddress& host, unsigned short port)
            : m_host(host), m_port(port) {
	    }

        // Inherited via INetworkState/////////////////////////////////////////////
        bool start(const sf::IpAddress addr, unsigned short port = 54000) override;
        bool stop() override;
        void poll(sf::Time timeout = sf::milliseconds(0)) override;
        bool send(const std::string& msg, ClientID id = {}) override;
        bool isServer() const override;
        bool isConnected() const override;
        bool canBroadcast() const override;
        void setAvatarKey(const std::string& key) override;
        std::string getAvatarKey() override;
		////////////////////////////////////////////////////////////////////////

		unsigned short Port() const override { return m_port; }
        struct Message {
            std::string raw;
            std::optional<JSONUtils> json;
        };
        std::function<void(const Message& message)> onMessage;
        std::function<void(const std::string avatarKey)> onConnect;

    private:
    
        void receive() override;

        sf::IpAddress m_host;
        unsigned short m_port;
        std::string m_avatarKey;
        sf::TcpSocket m_socket;
        sf::SocketSelector m_selector;
        bool m_connected{ false };
		void pushParsedMessage(const std::string& rawMessage);

};

