#pragma once

#include <string>
#include <vector>
#include "HashMap.h"
#include "Parser.h"

HashMap hm;

std::string handle_command(const std::string& buf) {
	std::vector<std::string> tokens = parse(buf);
	bool found;

	if (tokens.empty()) {
		return "-ERR no command specified\r\n";
	}

	if (tokens.front() == "GET" && tokens.size() >= 2) {
		std::string value = hm.get(tokens[1], found);
		if (found) {
			return "$" + std::to_string(value.length()) + "\r\n" + value + "\r\n";
		}
	}
	else if (tokens.front() == "SET" && tokens.size() >= 3) {
		hm.set(tokens[1], tokens[2]);
		return "+OK\r\n";
	}
	
	return "-ERR unknown command\r\n";
}