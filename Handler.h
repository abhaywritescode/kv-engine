#pragma once

#include <string>
#include <vector>
#include <algorithm>
#include "HashMap.h"
#include "Parser.h"

HashMap hm;

std::string handle_command(std::string& buf) {
	std::vector<std::string> tokens = parse(buf);
	bool found;

	if (tokens.empty()) {
		return "-ERR no command specified\r\n";
	}

	std::transform(tokens.front().begin(), tokens.front().end(), tokens.front().begin(),
		[](unsigned char c) { return std::toupper(c); });

	if (tokens.front() == "GET")
	{
		if (tokens.size() < 2) {
			return "-ERR no key specified\r\n";
		}

		std::string value = hm.get(tokens[1], found);
		if (found) {
			return "$" + std::to_string(value.length()) + "\r\n" + value + "\r\n";
		} else {
			return "$-1\r\n";
		}
	}
	else if (tokens.front() == "SET") {
		if (tokens.size() < 3) {
			return "-ERR no key or value specified\r\n";
		}

		hm.set(tokens[1], tokens[2]);
		return "+OK\r\n";
	}
	else if (tokens.front() == "DEL") {
		if (tokens.size() < 2) {
			return "-ERR no key specified\r\n";
		}

		hm.del(tokens[1]);
		return "+OK\r\n";
	}
	else if (tokens.front() == "PING") {
		return "+PONG\r\n";
	}
	
	return "-ERR unknown command\r\n";
}