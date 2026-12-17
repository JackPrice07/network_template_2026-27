#include "PacketManager.h"

sf::Packet PacketManager::packData(std::string _string, sf::Vector2f _origin, sf::Vector2f _destination) const
{
	sf::Packet packet;
	packet << _string << _origin.x << _origin.y << _destination.x << _destination.y;
	return packet;
}

void PacketManager::unPackData(sf::Packet& _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination)
{
	_packet >> _string >> _origin.x >> _origin.y >> _destination.x >> _destination.y;
}


