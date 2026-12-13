#include "Server.h"

void Server::init()
{
	if (listener == nullptr)
	{
		listener = std::make_unique<sf::TcpListener>();
	}
	//bind the listener to a port
	if (listener->listen(53000) != sf::Socket::Status::Done)
	{
		std::cout << "Couldn't bind listener to port 53000." << std::endl;
	}

	
	
}


void Server::run()
{
	std::cout << "server runnn";
	running = true;
	std::thread input_thread([&] {input();});
	input_thread.detach();

	

	while (running)
	{
		//Add new connection to the connections vector
		sf::TcpSocket& c_sock = *connections.emplace_back(std::make_unique<sf::TcpSocket>());

		// checks that the new connection finishes properly
		if (listener->accept(c_sock) != sf::Socket::Status::Done)
		{
			//Connection didn't finish properly remove it
			connections.pop_back();
			std::cout << "Connecion failed on server side" << std::endl;
			continue;
		}
		std::cout << "Client connected @ " << c_sock.getRemotePort() << std::endl;

		//create a thread that listens to the connected socket consturcted inside worker vector
		workers.emplace_back([&] {
			listen(c_sock);
			std::cout << "Disconnect detected" << std::endl;
			std::lock_guard<std::mutex> lck(mutex);

			for (int i = 0; i < connections.size(); i++)
			{
				if (connections[i]->getRemotePort() == c_sock.getRemotePort())
				{
					connections.erase(std::next(connections.begin(), i));
					break;
				}
			}
			});

		
	}


		
}

void Server::input()
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();

		sf::Packet packet = packetmanager.packData(str);

		

		std::lock_guard<std::mutex> lck(mutex);
		for (std::unique_ptr<sf::TcpSocket>& connection : connections)
		{
			//connection->send(reinterpret_cast<char*>(str.data()), str.length());
			connection->send(packet);

		}

	}
}





void Server::listen(sf::TcpSocket& c_socket)
{
	//keep socket active until connection is no longer valid
	bool continue_receiving = true;

	//char data[1028];
	//std::size_t received;

	while (continue_receiving)
	{
		sf::Packet packet;
		sf::Socket::Status status = c_socket.receive(packet);
		//sf::Socket::Status status = c_socket.receive(data, 1028, received);

		if (status == sf::Socket::Status::Disconnected)
		{
			continue_receiving = false;
			std::cout << "Disconnected" << std::endl;
		}

		if (status == sf::Socket::Status::Done)
		{
			relay(packet, c_socket);
		}

		//if (received < 1028) { data[received] = '\0'; }
		//relay(data, c_socket);

		//std::cout << reinterpret_cast<char*>(data) << std::endl;

		std::string string;
		sf::Vector2f origin;
		sf::Vector2f destination;
		
		packetmanager.unPackData(packet, string, origin, destination);

		if (string.length() > 0)
		{
			std::cout << string << std::endl;
		}

		if (origin.x >= 0 && destination.x >= 0)
		{
			std::cout << "functionran" << std::endl;
			//std::lock_guard<std::mutex> lck(board_mutex);
			//board->moveByCoords(origin,destination)
		}
	}

	c_socket.disconnect();
}
// std::string buffer
void Server::relay(sf::Packet packet, sf::TcpSocket& c_socket)
{
	//char* message = reinterpret_cast<char*>(buffer.data());

	std::lock_guard<std::mutex> lck(mutex);

	for (std::unique_ptr<sf::TcpSocket>& connection : connections)
	{
		if (connection->getRemotePort() != c_socket.getRemotePort())
		{
			//connection->send(message, buffer.size());
			connection->send(packet);
		}
	}
}


Server::Server(std::shared_ptr<Board> _board) : board(_board)
{

}






