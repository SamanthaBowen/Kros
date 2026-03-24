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

#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Collections_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Collections_hpp

#include <Kros/Utils/Pointers/fake_ptr.hpp>

#include "Base.hpp"
#include "PrimitiveCollections.hpp"

namespace Kros::Core::detail
{
	template <typename T, typename Iter>
	class object_cast_iter
	{
		private:
			Iter mIter;
		public:
			using difference_type = intptr_t;
			using value_type = T;
			using pointer = Utils::fake_ptr<T>;
			using reference = T;
			using iterator_category = std::iterator_traits<Iter>::iterator_category;

			inline object_cast_iter(Iter&& iter) :
				mIter(std::move(iter))
			{
			}

			inline bool operator ==(const object_cast_iter& rhs)
			{
				return mIter == rhs.mIter;
			}

			inline bool operator !=(const object_cast_iter& rhs)
			{
				return mIter != rhs.mIter;
			}

			inline T operator *() const
			{
				return object_cast<T>(*mIter);
			}

			inline object_cast_iter<T, Iter>& operator ++()
			{
				++mIter;
				return *this;
			}

			inline object_cast_iter<T, Iter> operator ++(int)
			{
				return object_cast_iter<T, Iter>(mIter++);
			}

			inline difference_type operator -(const object_cast_iter<T, Iter>& rhs)
			{
				return mIter - rhs.mIter;
			}
	};

	template <typename K, typename V, typename Iter>
	class object_cast_map_iter
	{
		private:
			Iter mIter;
		public:
			using difference_type = intptr_t;
			using value_type = std::pair<K, V>;
			using pointer = Utils::fake_ptr<std::pair<K, V>>;
			using reference = std::pair<K, V>;
			using iterator_category = std::iterator_traits<Iter>::iterator_category;

			inline object_cast_map_iter(Iter&& iter) :
				mIter(std::move(iter))
			{
			}

			inline bool operator ==(const object_cast_map_iter& rhs)
			{
				return mIter == rhs.mIter;
			}

			inline bool operator !=(const object_cast_map_iter& rhs)
			{
				return mIter != rhs.mIter;
			}

			inline reference operator *() const
			{
				return { object_cast<K>(mIter->first), object_cast<V>(mIter->second) };
			}

			inline object_cast_map_iter<K, V, Iter>& operator ++()
			{
				++mIter;
				return *this;
			}

			inline object_cast_map_iter<K, V, Iter> operator ++(int)
			{
				return object_cast_map_iter<K, V, Iter>(mIter++);
			}

			inline difference_type operator -(const object_cast_map_iter<K, V, Iter>& rhs)
			{
				return mIter - rhs.mIter;
			}
	};

	template <typename T, typename Iter>
	object_cast_iter<T, Iter> make_object_cast_iter(Iter&& iter)
	{
		return object_cast_iter<T, Iter>(std::move(iter));
	}

	template <typename K, typename V, typename Iter>
	object_cast_map_iter<K, V, Iter> make_object_cast_map_iter(Iter&& iter)
	{
		return object_cast_map_iter<K, V, Iter>(std::move(iter));
	}

	template <typename T, typename Allocator>
	class ObjectCaster<std::vector<T, Allocator>, std::enable_if_t<!std::is_same_v<std::vector<T, Allocator>, std::vector<Object>>>>
	{
		public:
			inline static Object ToObject(const std::vector<T, Allocator>& obj)
			{
				return std::vector<Object>(obj.begin(), obj.end());
			}

			inline static std::vector<T, Allocator> FromObject(const Object& obj)
			{
				auto vectorOfObjects = object_cast<std::vector<Object>>(obj);

				return
					std::vector<T, Allocator>
					(
						make_object_cast_iter<T>(vectorOfObjects.begin()),
						make_object_cast_iter<T>(vectorOfObjects.end())
					);
			}
	};

	template <typename... T>
	class ObjectCaster<std::tuple<T...>, std::enable_if_t<!(std::is_same_v<T, Object> and ...)>>
	{
		private:
			template <size_t... Indexes>
			static Object ToObject(const std::tuple<T...>& obj, std::index_sequence<Indexes...>)
			{
				return std::vector<Object> { std::get<Indexes>(obj)... };
			}

			template <size_t... Indexes>
			static std::tuple<T...> FromObject(const Object& obj, std::index_sequence<Indexes...>)
			{
				auto vectorOfObjects = object_cast<std::vector<Object>>(obj);

				if (vectorOfObjects.size() != sizeof...(T))
					throw std::bad_cast();

				return std::tuple<T...> { object_cast<T>(vectorOfObjects[Indexes])... };
			}
		public:
			static Object ToObject(const std::tuple<T...>& obj)
			{
				return ToObject(obj, std::index_sequence_for<T...>());
			}

			static std::tuple<T...> FromObject(const Object& obj)
			{
				return FromObject(obj, std::index_sequence_for<T...>());
			}
	};

	template <typename Key, typename Hash>
	class ObjectCaster<std::unordered_multiset<Key, Hash>, std::enable_if_t<!std::is_same_v<std::unordered_multiset<Key, Hash>, std::unordered_multiset<Object>>>>
	{
		public:
			static Object ToObject(const std::unordered_multiset<Key, Hash>& obj)
			{
				return std::unordered_multiset<Object>(obj.begin(), obj.end());
			}

			static std::unordered_multiset<Key, Hash> FromObject(const Object& obj)
			{
				auto mutlisetOfObjects = object_cast<std::unordered_multiset<Object>>(obj);

				return
					std::unordered_multiset<Key, Hash>
					(
						make_object_cast_iter<Key>(mutlisetOfObjects.begin()),
						make_object_cast_iter<Key>(mutlisetOfObjects.end())
					);
			}
	};

	template <typename Key, typename Compare>
	class ObjectCaster<std::multiset<Key, Compare>>
	{
		public:
			static Object ToObject(const std::multiset<Key, Compare>& obj)
			{
				return std::unordered_multiset<Object>(obj.begin(), obj.end());
			}

			static std::multiset<Key, Compare> FromObject(const Object& obj)
			{
				const auto& mutlisetOfObjects = object_cast<std::unordered_multiset<Object>>(obj);

				return
					std::multiset<Key, Compare>
					(
						make_object_cast_iter<Key>(mutlisetOfObjects.begin()),
						make_object_cast_iter<Key>(mutlisetOfObjects.end())
					);
			}
	};

	template <typename Key, typename Hash>
	class ObjectCaster<std::unordered_set<Key, Hash>, std::enable_if_t<!std::is_same_v<std::unordered_set<Key, Hash>, std::unordered_set<Object>>>>
	{
		public:
			static Object ToObject(const std::unordered_set<Key, Hash>& obj)
			{
				return std::unordered_multiset<Object>(obj.begin(), obj.end());
			}

			static std::unordered_set<Key, Hash> FromObject(const Object& obj)
			{
				auto mutlisetOfObjects = object_cast<std::unordered_multiset<Object>>(obj);

				// Verify set.
				for (auto iter = mutlisetOfObjects.begin(); iter != mutlisetOfObjects.end(); iter = mutlisetOfObjects.equal_range(*iter).second)
				{
					if (mutlisetOfObjects.count(*iter) > 1)
						throw std::bad_cast();
				}

				return
					std::unordered_set<Key, Hash>
					(
						make_object_cast_iter<Key>(mutlisetOfObjects.begin()),
						make_object_cast_iter<Key>(mutlisetOfObjects.end())
					);
			}
	};

	template <typename Key, typename Compare>
	class ObjectCaster<std::set<Key, Compare>>
	{
		public:
			static Object ToObject(const std::set<Key, Compare>& obj)
			{
				return std::unordered_multiset<Object>(obj.begin(), obj.end());
			}

			static std::set<Key, Compare> FromObject(const Object& obj)
			{
				auto mutlisetOfObjects = object_cast<std::unordered_multiset<Object>>(obj);

				// Verify set.
				for (auto iter = mutlisetOfObjects.begin(); iter != mutlisetOfObjects.end(); iter = mutlisetOfObjects.equal_range(*iter).second)
				{
					if (mutlisetOfObjects.count(*iter) > 1)
						throw std::bad_cast();
				}

				return
					std::set<Key, Compare>
					(
						make_object_cast_iter<Key>(mutlisetOfObjects.begin()),
						make_object_cast_iter<Key>(mutlisetOfObjects.end())
					);
			}
	};

	template <typename Key, typename T, typename Hash>
	class ObjectCaster<std::unordered_map<Key, T, Hash>, std::enable_if_t<!std::is_same_v<std::unordered_map<Key, T, Hash>, std::unordered_map<Object, Object>>>>
	{
		public:
			static Object ToObject(const std::unordered_map<Key, T, Hash>& val)
			{
				return std::unordered_set<MapEntry<Key, T>>(val.begin(), val.end());
			}

			static std::unordered_map<Key, T, Hash> FromObject(const Object& obj)
			{
				auto setOfMapEntries = object_cast<std::unordered_set<MapEntry<Key, T>>>(obj);

				return std::unordered_map<Key, T, Hash>(setOfMapEntries.begin(), setOfMapEntries.end());
			}
	};

	template <typename Key, typename T, typename Compare>
	class ObjectCaster<std::map<Key, T, Compare>>
	{
		public:
			static Object ToObject(const std::map<Key, T, Compare>& val)
			{
				return std::unordered_set<MapEntry<Key, T>>(val.begin(), val.end());
			}

			static std::map<Key, T, Compare> FromObject(const Object& obj)
			{
				auto setOfMapEntries = object_cast<std::unordered_set<MapEntry<Key, T>>>(obj);

				return std::map<Key, T, Compare>(setOfMapEntries.begin(), setOfMapEntries.end());
			}
	};
}

#endif
