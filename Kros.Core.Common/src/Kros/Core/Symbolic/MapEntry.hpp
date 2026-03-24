/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Core_Symbolic_MapEntry_hpp
#define Kros_Core_Symbolic_MapEntry_hpp

#include <functional>
#include <utility>

namespace Kros::Core
{
	template <typename K, typename V>
	struct MapEntry
	{
		K Key;
		V Value;

		template <typename KT = K, typename VT = V>
		inline MapEntry(KT&& key, VT&& value) :
			Key(std::forward<KT>(key)),
			Value(std::forward<VT>(value))
		{
		}

		template <typename OK = K, typename OV = V>
		inline MapEntry(const MapEntry<OK, OV>& other) :
			MapEntry(other.Key, other.Value)
		{
		}

		template <typename OK = K, typename OV = V>
		inline MapEntry(MapEntry<OK, OV>&& other) :
			MapEntry(std::move(other.Key), std::move(other.Value))
		{
		}

		template <typename OK = K, typename OV = V>
		inline MapEntry(const std::pair<OK, OV>& other) :
			MapEntry(other.first, other.second)
		{
		}

		template <typename OK = K, typename OV = V>
		inline MapEntry(std::pair<OK, OV>&& other) :
			MapEntry(std::move(other.first), std::move(other.second))
		{
		}

		inline operator std::pair<K, V>() const
		{
			return { Key, Value };
		}

		inline operator std::pair<const K, V>() const
		{
			return { Key, Value };
		}

		template <typename RK = K, typename RV = V>
		inline bool operator ==(const MapEntry<RK, RV>& rhs) const
		{
			return (Key == rhs.Key) && (Value == rhs.Value);
		}

		template <typename RK = K, typename RV = V>
		inline bool operator !=(const MapEntry<RK, RV>& rhs) const
		{
			return !(*this == rhs);
		}
	};
};

namespace std
{
	template <typename K, typename V>
	struct hash<Kros::Core::MapEntry<K, V>>
	{
		inline size_t operator ()(const Kros::Core::MapEntry<K, V>& obj) const
		{
			// Hashing just the key should work perfectly fine given the use cases.
			return std::hash<K>()(obj.Key);
		}
	};
}

#endif
