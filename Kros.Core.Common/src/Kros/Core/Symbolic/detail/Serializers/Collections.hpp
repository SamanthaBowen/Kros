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

#ifndef Kros_Core_Symbolic_detail_Serializers_Collections_hpp
#define Kros_Core_Symbolic_detail_Serializers_Collections_hpp

#include <array>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <tuple>
#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"
#include "Integers.hpp"

#include "../Set.hpp"

namespace Kros::Core::detail
{
	template <typename T>
	struct SerializerVariableSizedCollection
	{
		inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
		{
			const auto count = Serializer<uint64_t>::Read(data, meta);

			for (size_t i = 0; i < count; ++i)
				Serializer<T>::Skip(data, meta, outMeta);
		}
	};

	template <typename First, typename Second>
	struct Serializer<std::pair<First, Second>>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
		{
			Serializer<First>::Skip(data, meta, outMeta);
			Serializer<Second>::Skip(data, meta, outMeta);
		}

		inline static std::pair<First, Second> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			return
				{
					Serializer<First>::Read(data, meta),
					Serializer<Second>::Read(data, meta)
				};
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::pair<First, Second>& obj)
		{
			Serializer<First>::Write(data, meta, obj.first);
			Serializer<Second>::Write(data, meta, obj.second);
		}
	};

	template <typename T, size_t L>
	struct Serializer<std::array<T, L>>
	{
		private:
			template <size_t Index>
			inline static T ReadElement(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
			{
				return Serializer<T>::Read(data, meta);
			}

			template <size_t... Indexes>
			inline static std::array<T, L> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, std::index_sequence<Indexes...>)
			{
				return { ReadElement<Indexes>(data, meta)... };
			}
		public:
			inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
			{
				for (size_t i = 0; i < L; ++i)
					Serializer<T>::Skip(data, meta, outMeta);
			}

			inline static std::array<T, L> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
			{
				return Read(data, meta, std::make_index_sequence<L>{});
			}

			inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::array<T, L>& obj)
			{
				for (size_t i = 0; i < L; ++i)
					Serializer<T>::Write(data, meta, obj[i]);
			}
	};

	template <typename T, typename Allocator>
	struct Serializer<std::vector<T, Allocator>> : SerializerVariableSizedCollection<T>
	{
		inline static std::vector<T, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			std::vector<T, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, meta);
			result.reserve(count);

			for (size_t i = 0; i < count; ++i)
				result.push_back(Serializer<T>::Read(data, meta));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::vector<T, Allocator>& obj)
		{
			Serializer<uint64_t>::Write(data, meta, obj.size());

			for (const auto& item : obj)
				Serializer<T>::Write(data, meta, item);
		}
	};

	template <typename... T>
	struct Serializer<std::tuple<T...>>
	{
		private:
			template <size_t... Indexes>
			inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta, std::index_sequence<Indexes...>)
			{
				return (std::get<Indexes>(Serializer<T>::Skip(data, meta, outMeta)), ...);
			}

			template <size_t... Indexes>
			inline static std::tuple<T...> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, std::index_sequence<Indexes...>)
			{
				return { std::get<Indexes>(Serializer<T>::Read(data, meta))... };
			}

			template <size_t... Indexes>
			inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::tuple<T...>& obj, std::index_sequence<Indexes...>)
			{
				(Serializer<T>::Write(data, meta, std::get<Indexes>(obj)), ...);
			}
		public:
			inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
			{
				return Skip(data, meta, outMeta, std::index_sequence_for<T...>());
			}

			inline static std::tuple<T...> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
			{
				return Read(data, meta, std::index_sequence_for<T...>());
			}

			inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::tuple<T...>& obj)
			{
				Write(data, meta, obj, std::index_sequence_for<T...>());
			}
	};

	template <typename Key, typename KeyCompare, typename Allocator>
	struct Serializer<std::set<Key, KeyCompare, Allocator>> : SerializerVariableSizedCollection<Key>
	{
		inline static std::set<Key, KeyCompare, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			std::set<Key, KeyCompare, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, meta);

			for (size_t i = 0; i < count; ++i)
				result.insert(Serializer<Key>::Read(data, meta));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::set<Key, KeyCompare, Allocator>& obj)
		{
			Serializer<uint64_t>::Write(data, meta, obj.size());

			for (const auto& item : obj)
				Serializer<Key>::Write(data, meta, item);
		}
	};

	template <typename Key, typename KeyCompare, typename Allocator>
	struct Serializer<std::multiset<Key, KeyCompare, Allocator>> : SerializerVariableSizedCollection<Key>
	{
		inline static std::multiset<Key, KeyCompare, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			std::multiset<Key, KeyCompare, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, meta);

			for (size_t i = 0; i < count; ++i)
				result.insert(Serializer<Key>::Read(data, meta));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::multiset<Key, KeyCompare, Allocator>& obj)
		{
			Serializer<uint64_t>::Write(data, meta, obj.size());

			for (const auto& item : obj)
				Serializer<Key>::Write(data, meta, item);
		}
	};

	template <typename Key, typename Hash, typename HashEqual, typename Allocator>
	struct Serializer<std::unordered_set<Key, Hash, HashEqual, Allocator>> : SerializerVariableSizedCollection<Key>
	{
		inline static std::unordered_set<Key, Hash, HashEqual, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			std::unordered_set<Key, Hash, HashEqual, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, meta);

			for (size_t i = 0; i < count; ++i)
				result.insert(Serializer<Key>::Read(data, meta));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::unordered_set<Key, Hash, HashEqual, Allocator>& obj)
		{
			Set<Key> set(obj.begin(), obj.end());

			Serializer<Set<Key>>::Write(data, meta, std::move(set));
		}
	};

	template <typename Key, typename Hash, typename HashEqual, typename Allocator>
	struct Serializer<std::unordered_multiset<Key, Hash, HashEqual, Allocator>> : SerializerVariableSizedCollection<Key>
	{
		inline static std::unordered_multiset<Key, Hash, HashEqual, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			std::unordered_multiset<Key, Hash, HashEqual, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, meta);

			for (size_t i = 0; i < count; ++i)
				result.insert(Serializer<Key>::Read(data, meta));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::unordered_multiset<Key, Hash, HashEqual, Allocator>& obj)
		{
			Multiset<Key> multiset(obj.begin(), obj.end());

			Serializer<Multiset<Key>>::Write(data, meta, std::move(multiset));
		}
	};

	template <typename Key, typename T, typename KeyCompare, typename Allocator>
	struct Serializer<std::map<Key, T, KeyCompare, Allocator>> : SerializerVariableSizedCollection<std::pair<Key, T>>
	{
		inline static std::map<Key, T, KeyCompare, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			std::map<Key, T, KeyCompare, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, meta);

			for (size_t i = 0; i < count; ++i)
				result.insert(Serializer<std::pair<Key, T>>::Read(data, meta));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::map<Key, T, KeyCompare, Allocator>& obj)
		{
			Serializer<uint64_t>::Write(data, meta, obj.size());

			for (const auto& item : obj)
				Serializer<std::pair<Key, T>>::Write(data, meta, item);
		}
	};

	template <typename Key, typename T, typename KeyCompare, typename Allocator>
	struct Serializer<std::unordered_map<Key, T, KeyCompare, Allocator>> : SerializerVariableSizedCollection<std::pair<Key, T>>
	{
		inline static std::unordered_map<Key, T, KeyCompare, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			std::unordered_map<Key, T, KeyCompare, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, meta);

			for (size_t i = 0; i < count; ++i)
				result.insert(Serializer<std::pair<Key, T>>::Read(data, meta));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::unordered_map<Key, T, KeyCompare, Allocator>& obj)
		{
			Serializer<uint64_t>::Write(data, meta, obj.size());

			for (const auto& item : obj)
				Serializer<std::pair<Key, T>>::Write(data, meta, item);
		}
	};
}

#endif
