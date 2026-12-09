/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include <cassert>
#include <map>
#include <vector>

namespace Storage {

class DownloadTransportLoad {
public:
	void change(int transport, int origin, int delta) {
		auto &origins = _loads[transport];
		auto &amount = origins[origin];
		amount += delta;
		assert(amount >= 0);
		if (!amount) {
			origins.erase(origin);
			if (origins.empty()) {
				_loads.erase(transport);
			}
		}
	}

	// Taking a snapshot allows the caller to migrate requests during iteration.
	[[nodiscard]] std::vector<int> owners(int transport) const {
		auto result = std::vector<int>();
		if (const auto i = _loads.find(transport); i != _loads.end()) {
			result.reserve(i->second.size());
			for (const auto &[origin, bytes] : i->second) {
				result.push_back(origin);
			}
		}
		return result;
	}

private:
	std::map<int, std::map<int, int>> _loads;
};

} // namespace Storage
