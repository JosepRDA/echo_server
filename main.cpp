/* Echo Server & Client: Create a simple server that receives a message from a client and sends it back.
 * This introduces asio::io_context and basic socket handling */

// I'm not even gonna write a client. Just gonna use netcat since i only need to listen and receive a raw
// stream of bytes. No big deal.

#include "pch.hpp"

// a simple macro for managing allocs
#define kb(x) ((x) * 1024)

using asio::ip::tcp;

int main(int argc, char* argv[]) {
	if (argc < 2) {
		std::cerr << "Usage: server <port>\n";
		return 1;
	}

	try {
		asio::io_context io;
		tcp::acceptor acceptor(io, tcp::endpoint(
					tcp::v4(), atoi(argv[1]))
		); // accepting any connections, since it's bound to 0.0.0.0

		for (;;) {
			tcp::socket socket(io);
			acceptor.accept(socket);

			std::array<char, kb(1)> buffer;
			
			asio::error_code ignored_error;
			asio::read(socket, 
					asio::buffer(buffer, buffer.size()), ignored_error);

			// write back immediately after read
			asio::write(socket,
					asio::buffer(buffer, buffer.size()), ignored_error);
		}
	} catch (std::exception& e) {
		std::cerr << e.what() << std::endl;
	}

	return 0;
}
