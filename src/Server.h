#pragma once
#include <SFML/Network.hpp>
#include <thread>
#include <vector>
#include <iostream>
#include <mutex>
#include <memory>
#include "Board.h";
#include "PacketManager.h"
class Server
{
public:
	void init();
	void run();
	void listen(sf::TcpSocket& c_socket);
	void send(std::string buffer, sf::TcpSocket& c_socket);
	void input();
	void send_move(sf::Packet packet);
	
	void relay(sf::Packet packet,sf::TcpSocket& c_socket);
	Server(std::shared_ptr<Board> board);
	


private:
		
		PacketManager packetmanager;
		std::shared_ptr<Board> board;
		std::vector<std::thread> workers;
		std::vector<std::unique_ptr<sf::TcpSocket>> connections;

		std::unique_ptr<sf::TcpListener> listener;
		
		int nextPlayerNumber;
		bool running = true;
		std::mutex mutex;

};