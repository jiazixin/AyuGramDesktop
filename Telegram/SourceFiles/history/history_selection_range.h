/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include <algorithm>

namespace HistoryView {

// A collapsed album may stand for a single selected photo at either end.
// The caller retains its ordinary eligibility and selection limit checks.
template <typename Item, typename Group, typename SelectOne, typename SelectGroup>
void SelectShiftRangeItem(
		Item item,
		Item anchor,
		Item target,
		bool targetAsGroup,
		Group lookupGroup,
		SelectOne selectOne,
		SelectGroup selectGroup) {
	const auto id = item->groupId();
	if (!id || (targetAsGroup && id == target->groupId())
		|| (id != anchor->groupId() && id != target->groupId())) {
		selectGroup(item);
	} else if (const auto group = lookupGroup(item)) {
		const auto first = std::min(anchor->position(), target->position());
		const auto last = std::max(anchor->position(), target->position());
		for (const auto &member : group->items) {
			if (member->position() >= first && member->position() <= last) {
				selectOne(member);
			}
		}
	} else {
		selectOne(item);
	}
}

template <typename Group, typename Id>
[[nodiscard]] bool AlbumCrossesRange(const Group *group, Id low, Id high) {
	return group && std::any_of(group->items.begin(), group->items.end(), [&](auto other) {
		return other->id < low || other->id > high;
	});
}

} // namespace HistoryView
