#pragma once

#include <unordered_map>
#include <string>
#include <fstream>
#include <stdexcept>
#include "Config.h"

class Serializer {
public:
	void serialize(const std::unordered_map<std::string, std::string>& map) {
		std::ofstream out(SNAPSHOT_FILE_PATH, std::ios::binary);
		if (!out) {
			throw std::runtime_error("Failed to open file.");
		}

		size_t mapSize = map.size();
		out.write(reinterpret_cast<const char*>(&mapSize), sizeof(mapSize));

		for (const auto& pair : map) {
			const auto key = pair.first;
			const auto val = pair.second;

			size_t keyLen = key.size();
			size_t valLen = val.size();

			out.write(reinterpret_cast<const char*>(&keyLen), sizeof(keyLen));
			out.write(key.data(), keyLen);

			out.write(reinterpret_cast<const char*>(&valLen), sizeof(valLen));
			out.write(val.data(), valLen);
		}
	}

	std::unordered_map<std::string, std::string> deserialize() {
		std::unordered_map<std::string, std::string> map;
		std::ifstream in(SNAPSHOT_FILE_PATH, std::ios::binary);
		if (!in) {
			throw std::runtime_error("Failed to open file.");
		}

		size_t mapSize;
		in.read(reinterpret_cast<char*>(&mapSize), sizeof(mapSize));
		map.reserve(mapSize);

		for (size_t i = 0; i < mapSize; i++) {
			size_t keyLen;
			in.read(reinterpret_cast<char*>(&keyLen), sizeof(keyLen));
			std::string key(keyLen, '\0');
			in.read(&key[0], keyLen);

			size_t valLen;
			in.read(reinterpret_cast<char*>(&valLen), sizeof(valLen));
			std::string val(valLen, '\0');
			in.read(&val[0], valLen);

			map[std::move(key)] = std::move(val);
		}

		return map;
	}
};
