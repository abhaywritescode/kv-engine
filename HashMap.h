#pragma once

#include <unordered_map>
#include <string>
#include <mutex>
#include <thread>
#include <chrono>
#include "Serializer.h"

class HashMap : public Serializer {
private:
	std::unordered_map<std::string, std::string> map;
	std::mutex mtx;

public:
	HashMap() {
		try {
			map = deserialize();
		} catch (const std::runtime_error& e) {
			std::cerr << "Error deserializing map: " << e.what() << "\n";
		}

		std::thread([this]() {
			while (true) {
				std::this_thread::sleep_for(std::chrono::seconds(10));

				std::unique_lock<std::mutex> lock(mtx);
				serialize(map);
				lock.unlock();
			}
		}).detach();
	}

	void set(const std::string& key, const std::string& value) {
		std::unique_lock<std::mutex> lock(mtx);
		map[key] = value;
		lock.unlock();
	}

	std::string get(const std::string& key, bool& found) {
		std::string value;
		found = false;
		std::unique_lock<std::mutex> lock(mtx);

		auto it = map.find(key);
		if (it != map.end()) {
			value = it->second;
			found = true;
		}

		lock.unlock();
		return value;
	}

	void del(const std::string& key) {
		std::unique_lock<std::mutex> lock(mtx);
		map.erase(key);
		lock.unlock();
	}
};