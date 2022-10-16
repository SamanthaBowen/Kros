#ifndef Kros_Core_Symbolic_detail_Serializers_Collections_hpp
#define Kros_Core_Symbolic_detail_Serializers_Collections_hpp

#include <array>
#include <set>
#include <unordered_set>
#include <map>
#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"
#include "Integers.hpp"

#include "../Set.hpp"

namespace Kros::Core::detail
{
	template <typename First, typename Second>
	struct Serializer<std::pair<First, Second>>
	{
		inline static std::pair<First, Second> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			return
				{
					Serializer<First>::Read(data, extra),
					Serializer<Second>::Read(data, extra)
				};
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const std::pair<First, Second>& obj)
		{
			Serializer<First>::Write(data, extra, obj.first);
			Serializer<Second>::Write(data, extra, obj.second);
		}
	};

	template <typename T, size_t L>
	struct Serializer<std::array<T, L>>
	{
		private:
			template <size_t Index>
			inline static T ReadElement(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
			{
				return Serializer<T>::Read(data, extra);
			}

			template <size_t... Indexes>
			inline static std::array<T, L> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra, std::index_sequence<Indexes...>)
			{
				return { ReadElement<Indexes>(data, extra)... };
			}
		public:
			inline static void Skip(Utils::array_view<uint8_t>& data)
			{
				for (size_t i = 0; i < L; ++i)
					Serializer<T>::Skip(data);
			}

			inline static std::array<T, L> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
			{
				return Read(data, extra, std::make_index_sequence<L>{});
			}

			inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const std::array<T, L>& obj)
			{
				for (size_t i = 0; i < L; ++i)
					Serializer<T>::Write(data, extra, obj[i]);
			}
	};

	template <typename T, typename Allocator>
	struct Serializer<std::vector<T, Allocator>>
	{
		inline static std::vector<T, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			std::vector<T, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, extra);
			result.reserve(count);

			for (size_t i = 0; i < count; ++i)
				result.push_back(Serializer<T>::Read(data, extra));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const std::vector<T, Allocator>& obj)
		{
			Serializer<uint64_t>::Write(data, extra, obj.size());

			for (const auto& item : obj)
				Serializer<T>::Write(data, extra, item);
		}
	};

	template <typename Key, typename KeyCompare, typename Allocator>
	struct Serializer<std::set<Key, KeyCompare, Allocator>>
	{
		inline static std::set<Key, KeyCompare, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			std::set<Key, KeyCompare, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, extra);

			for (size_t i = 0; i < count; ++i)
				result.insert(Serializer<Key>::Read(data, extra));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const std::set<Key, KeyCompare, Allocator>& obj)
		{
			Serializer<uint64_t>::Write(data, extra, obj.size());

			for (const auto& item : obj)
				Serializer<Key>::Write(data, extra, item);
		}
	};

	template <typename Key, typename KeyCompare, typename Allocator>
	struct Serializer<std::multiset<Key, KeyCompare, Allocator>>
	{
		inline static std::multiset<Key, KeyCompare, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			std::multiset<Key, KeyCompare, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, extra);

			for (size_t i = 0; i < count; ++i)
				result.insert(Serializer<Key>::Read(data, extra));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const std::multiset<Key, KeyCompare, Allocator>& obj)
		{
			Serializer<uint64_t>::Write(data, extra, obj.size());

			for (const auto& item : obj)
				Serializer<Key>::Write(data, extra, item);
		}
	};

	template <typename Key, typename Hash, typename HashEqual, typename Allocator>
	struct Serializer<std::unordered_set<Key, Hash, HashEqual, Allocator>>
	{
		inline static std::unordered_set<Key, Hash, HashEqual, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			std::unordered_set<Key, Hash, HashEqual, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, extra);

			for (size_t i = 0; i < count; ++i)
				result.insert(Serializer<Key>::Read(data, extra));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const std::unordered_set<Key, Hash, HashEqual, Allocator>& obj)
		{
			Set<Key> set(obj.begin(), obj.end());

			Serializer<Set<Key>>::Write(data, extra, move(set));
		}
	};

	template <typename Key, typename Hash, typename HashEqual, typename Allocator>
	struct Serializer<std::unordered_multiset<Key, Hash, HashEqual, Allocator>>
	{
		inline static std::unordered_multiset<Key, Hash, HashEqual, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			std::unordered_multiset<Key, Hash, HashEqual, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, extra);

			for (size_t i = 0; i < count; ++i)
				result.insert(Serializer<Key>::Read(data, extra));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const std::unordered_multiset<Key, Hash, HashEqual, Allocator>& obj)
		{
			Multiset<Key> multiset(obj.begin(), obj.end());

			Serializer<Multiset<Key>>::Write(data, extra, move(multiset));
		}
	};

	template <typename Key, typename T, typename KeyCompare, typename Allocator>
	struct Serializer<std::map<Key, T, KeyCompare, Allocator>>
	{
		inline static std::map<Key, T, KeyCompare, Allocator> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			std::map<Key, T, KeyCompare, Allocator> result;

			const auto count = Serializer<uint64_t>::Read(data, extra);

			for (size_t i = 0; i < count; ++i)
				result.insert(Serializer<std::pair<Key, T>>::Read(data, extra));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const std::map<Key, T, KeyCompare, Allocator>& obj)
		{
			Serializer<uint64_t>::Write(data, extra, obj.size());

			for (const auto& item : obj)
				Serializer<std::pair<Key, T>>::Write(data, extra, item);
		}
	};
}

#endif
