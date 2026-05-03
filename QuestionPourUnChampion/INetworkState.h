#pragma once
#include <string>
#include <optional>
#include <SFML/Network.hpp>
class INetworkState {
public:
    using ClientID = unsigned int;
    struct ClientInfo {
        ClientID id{};
        sf::IpAddress address{};
        unsigned short remotePort{};
    };
    virtual ~INetworkState() = default;

    virtual bool start(const sf::IpAddress addr, unsigned short port = 54000) = 0;
    virtual bool stop() = 0;
    virtual bool send(const std::string& msg, ClientID id = {}) = 0;
    virtual void setAvatarKey(const std::string& key) = 0;
    virtual std::string getAvatarKey() = 0;
    virtual void poll(sf::Time timeout = sf::milliseconds(0)) = 0;
	virtual unsigned short Port() const = 0;
    virtual bool isConnected() const = 0;
    virtual bool canBroadcast() const = 0;
    virtual bool isServer() const = 0;
protected:
    virtual void receive() = 0;
};
