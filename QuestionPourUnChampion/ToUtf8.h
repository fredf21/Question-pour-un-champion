#pragma once
#include <cstring>
#include <string>
#include <type_traits>
#include <SFML/System/String.hpp>
template<typename T>
sf::String makeToUtf8(const T& value) {
	if constexpr (std::is_same_v<std::decay_t<T>, std::string>) {
		return sf::String::fromUtf8(value.begin(), value.end());
	}
	else if constexpr(std::is_same_v<std::decay_t<T>, const char*> ||
		std::is_same_v<std::decay_t<T>, char*>)
		return sf::String::fromUtf8(value, value + std::strlen(value));
}
