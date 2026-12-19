#include <boost/asio.hpp>
#include <iostream>
#include "Server.h"
#include "Config.h"

int main() {
	try {
		boost::asio::io_context io_context;

		server s(io_context, DEFAULT_PORT);
		std::cout << "KV Engine is listening at " << DEFAULT_PORT << "\n";

		io_context.run();
	}
	catch (std::exception& e) {
		std::cerr << "Exception: " << e.what() << "\n";
	}

	return 0;
}