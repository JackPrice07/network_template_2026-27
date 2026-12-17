#pragma once
#include <SFML/Network.hpp>
#include <iostream>
#include <atomic>
#include <thread>
#include "Board.h"
#include "PacketManager.h"

class Client {
public:
	void connect();
	void input();
	void run();
	void send_move(sf::Packet packet);
	std::atomic<bool> running = false;
	std::atomic<bool> connected = false;
	Client(std::shared_ptr<Board> board);
	

private:
	int clientPlayerNumber;
	PacketManager packetmanager;
	std::shared_ptr<Board> board;
	std::unique_ptr<sf::TcpSocket> socket;
};