#pragma once

#include <unordered_map>
#include <string>
#include <mutex>

class HashMap {
private:
	std::unordered_map<std::string, std::string> map;
	std::mutex mtx;

public:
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