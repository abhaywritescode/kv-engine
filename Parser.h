#pragma once

#include <string>
#include <vector>


std::vector<std::string> parse(const std::string& buf) {
	std::string delimeter = "\r\n";
	std::vector<std::string> tokens;

	size_t start = 0;
	size_t end = buf.find(delimeter);

	std::string subStr;
	while (end != std::string::npos) {
		subStr = buf.substr(start, end - start);

		if (!subStr.empty() && subStr.front() != '*' && subStr.front() != '$')
			tokens.push_back(subStr);

		start = end + delimeter.length();
		end = buf.find(delimeter, start);
	}
	subStr = buf.substr(start);
	if (!subStr.empty() && subStr.front() != '*' && subStr.front() != '$')
		tokens.push_back(buf.substr(start));

	return tokens;
}