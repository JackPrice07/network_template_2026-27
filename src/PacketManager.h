#pragma once

#include <SFML/Network.hpp>
#include <string>;


class PacketManager
{
public:

	sf::Packet packData(std::string _string = "", sf::Vector2f _origin = {-1,-1}, sf::Vector2f _destination = {-1,-1}) const;
	void unPackData(sf::Packet& _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination);


private:

};