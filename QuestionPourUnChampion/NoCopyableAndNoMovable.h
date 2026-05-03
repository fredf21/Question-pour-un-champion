#pragma once
class NoCopyableAndNoMovable
{
	public:
		//sf::NonCopyable
	NoCopyableAndNoMovable() = default;
	~NoCopyableAndNoMovable() = default;

	NoCopyableAndNoMovable(const NoCopyableAndNoMovable&) = delete;
	NoCopyableAndNoMovable& operator=(const NoCopyableAndNoMovable&) = delete;

	NoCopyableAndNoMovable(NoCopyableAndNoMovable&&) = delete;
	NoCopyableAndNoMovable& operator=(NoCopyableAndNoMovable&&) = delete;
};

