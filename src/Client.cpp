#include "Client.h"
#include "PacketManager.h"

void Client::connect()
{
	if (socket == nullptr) {
		socket = std::make_unique<sf::TcpSocket>();
	}

	if (socket->connect(*sf::IpAddress::fromString("127.0.0.1"), 53000) == sf::Socket::Status::Done)
	{
		std::cout << "You're connected!" << std::endl;
		connected = true;
	}
	else
	{
		std::cout << "failed to connect to 127.0.0.1::53000" << std::endl;
	}
}

void Client::input()
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();

		sf::Packet packet = packetmanager.packData(str);

		//sf::Packet packet = PacketManager::packData(str);
		
		if (connected)
		{
			//socket->send(reinterpret_cast<char*>(str.data()), str.length());
			std::cout << "sending packet" << std::endl;
			socket->send(packet);
			std::cout << "sent packet" << std::endl;
		}
	}
}

void Client::run()
{
	running = true;

	std::thread input_thread([&] {input();});

	input_thread.detach();

	//recieve messages
	while (running)
	{
		//char static_buffer[1028];
		while (connected)
		{
			//std::size_t recieved;
			//sf::Socket::Status status = socket->receive(static_buffer, 1028, recieved);
			sf::Packet packet;
			sf::Socket::Status status = socket->receive(packet);

			if (status == sf::Socket::Status::Disconnected)
			{
				connected = false;
				std::cout << "clean disconnection" << std::endl;
				socket->disconnect();
				break;
			}
			else
			{

				std::string string;
				sf::Vector2f origin;
				sf::Vector2f destination;

				packetmanager.unPackData(packet, string, origin, destination);

				if (string.length() > 0)
				{
					std::cout << string <<std::endl;
				}

				if (origin.x >= 0 && destination.x >= 0)
				{

					
					board->moveByCoords(origin, destination);
				}

				//treat all data as string and append null terminator
				//if (recieved < 1028) static_buffer[recieved] = '\0';
				//std::cout << static_buffer << std::endl;
				
			}
		}
	}
}


Client::Client(std::shared_ptr<Board> _board) : board(_board)
{

}

void Client::send_move(sf::Packet packet)
{
	if (connected)
	{
		socket->send(packet);
	}
}

