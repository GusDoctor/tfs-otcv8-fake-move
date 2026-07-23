// Copyright 2023 The Forgotten Server Authors. All rights reserved.
// Use of this source code is governed by the GPL-2.0 License that can be found in the LICENSE file.

#include "otpch.h"

#include "networkmessage.h"

#include "container.h"
#include "podium.h"

#include <boost/locale.hpp>

namespace {

template <size_t N>
bool containsClientId(const std::array<uint16_t, N>& clientIds, uint16_t clientId)
{
	return std::binary_search(clientIds.begin(), clientIds.end(), clientId);
}

constexpr std::array<uint16_t, 141> nonStackableClientIds1098 = {
    643,   644,   649,   942,   946,   947,   948,   2878,  2892,  2894,  3020,  3023,  3024,  3036,  3037,
    3038,  3039,  3041,  3058,  3060,  3062,  3068,  3076,  3077,  3078,  3104,  3105,  3106,  3107,  3108,
    3109,  3110,  3111,  3112,  3113,  3115,  3116,  3117,  3118,  3119,  3120,  3121,  3122,  3123,  3124,
    3125,  3126,  3127,  3128,  3129,  3130,  3131,  3135,  3136,  3137,  3138,  3139,  3140,  3141,  3142,
    3143,  3144,  3594,  3655,  3658,  3659,  3660,  3661,  3668,  4831,  4839,  4871,  5014,  5479,  5804,
    5808,  5809,  5875,  5884,  5885,  5892,  5919,  5943,  5951,  6099,  6100,  6102,  6277,  6278,  6279,
    6392,  6393,  6500,  6534,  6535,  6536,  6537,  6539,  6540,  6546,  6558,  6574,  7290,  7372,  7373,
    7374,  7375,  7376,  7377,  8019,  8020,  9027,  9028,  9067,  9079,  9080,  9081,  9082,  9083,  9084,
    9085,  9086,  9087,  9088,  9613,  11584, 11586, 11588, 11982, 12517, 12551, 12552, 12553, 12554, 12555,
    12556, 14009, 14681, 16279, 20276, 20310,
};

constexpr std::array<uint16_t, 14> stackableClientIds1098 = {
    22029, 22030, 22031, 22032, 22033, 22034, 22035, 22036, 22037, 22038, 22039, 22040, 22041, 22042,
};

constexpr std::array<uint16_t, 17> nonAnimatedClientIds1098 = {
    4882, 4883, 4891, 4893, 4894, 4895, 4903, 5456, 5458, 11394, 11395, 11396, 11397, 11398, 21841, 22009, 23614,
};

bool hasCount1098(const ItemType& itemType)
{
	if (containsClientId(nonStackableClientIds1098, itemType.clientId)) {
		return false;
	}
	if (containsClientId(stackableClientIds1098, itemType.clientId)) {
		return true;
	}
	return itemType.stackable;
}

bool hasAnimationPhase1098(const ItemType& itemType)
{
	return itemType.isAnimation && !containsClientId(nonAnimatedClientIds1098, itemType.clientId);
}

} // namespace

std::string NetworkMessage::getString(uint16_t stringLen /* = 0*/)
{
	if (stringLen == 0) {
		stringLen = get<uint16_t>();
	}

	if (!canRead(stringLen)) {
		return {};
	}

	auto it = buffer.data() + info.position;
	info.position += stringLen;

	std::string_view latin1Str{reinterpret_cast<char*>(it), stringLen};
	return boost::locale::conv::to_utf<char>(latin1Str.data(), latin1Str.data() + latin1Str.size(), "ISO-8859-1",
	                                         boost::locale::conv::skip);
}

Position NetworkMessage::getPosition()
{
	Position pos;
	pos.x = get<uint16_t>();
	pos.y = get<uint16_t>();
	pos.z = getByte();
	return pos;
}

void NetworkMessage::addString(std::string_view value)
{
	std::string latin1Str = boost::locale::conv::from_utf<char>(value.data(), value.data() + value.size(), "ISO-8859-1",
	                                                            boost::locale::conv::skip);
	size_t stringLen = latin1Str.size();
	if (!canAdd(stringLen + 2) || stringLen > 8192) {
		return;
	}

	add<uint16_t>(stringLen);
	std::memcpy(buffer.data() + info.position, latin1Str.data(), stringLen);
	info.position += stringLen;
	info.length += stringLen;
}

void NetworkMessage::addDouble(double value, uint8_t precision /* = 2*/)
{
	addByte(precision);
	add<uint32_t>(static_cast<uint32_t>((value * std::pow(static_cast<float>(10), precision)) +
	                                    std::numeric_limits<int32_t>::max()));
}

void NetworkMessage::addBytes(const char* bytes, size_t size)
{
	if (!canAdd(size) || size > 8192) {
		return;
	}

	std::memcpy(buffer.data() + info.position, bytes, size);
	info.position += size;
	info.length += size;
}

void NetworkMessage::addPaddingBytes(size_t n)
{
	if (!canAdd(n)) {
		return;
	}

	std::fill_n(buffer.data() + info.position, n, 0x33);
	info.length += n;
}

void NetworkMessage::addPosition(const Position& pos)
{
	add<uint16_t>(pos.x);
	add<uint16_t>(pos.y);
	addByte(pos.z);
}

void NetworkMessage::addItem(uint16_t id, uint8_t count)
{
	const ItemType& it = Item::items[id];

	add<uint16_t>(it.clientId);
	addByte(0xFF); // MARK_UNMARKED

	if (hasCount1098(it)) {
		addByte(count);
	} else if (it.isSplash() || it.isFluidContainer()) {
		addByte(fluidMap[count & 7]);
	}

	if (hasAnimationPhase1098(it)) {
		addByte(0xFE); // random phase (0xFF for async)
	}
}

void NetworkMessage::addItem(const Item* item)
{
	const ItemType& it = Item::items[item->getID()];

	add<uint16_t>(it.clientId);
	addByte(0xFF); // MARK_UNMARKED

	if (hasCount1098(it)) {
		addByte(std::min<uint16_t>(0xFF, item->getSubType()));
	} else if (it.isSplash() || it.isFluidContainer()) {
		addByte(fluidMap[item->getFluidType() & 7]);
	}

	if (hasAnimationPhase1098(it)) {
		addByte(0xFE); // random phase (0xFF for async)
	}
}

void NetworkMessage::addItemId(uint16_t itemId) { add<uint16_t>(Item::items[itemId].clientId); }
