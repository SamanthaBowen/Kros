#ifndef Kros_Core_Symbolic_detail_CustomObjectConverter_hpp
#define Kros_Core_Symbolic_detail_CustomObjectConverter_hpp

#include <memory>
#include <type_traits>
#include <iostream>

#include <Kros/Utils/Casts.hpp>

#include "Kros/Core/Symbolic/Opaque.hpp"
#include "Kros/Core/Symbolic/Object.hpp"

namespace Kros::Core
{
	class Opaque;
}

namespace Kros::Core::detail
{
	template <typename T, typename Enabled = void>
	class CustomObjectConverter;

	template <typename T>
	class CustomObjectConverter<std::shared_ptr<T>, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		public:
			static Object ToObject(const std::shared_ptr<T>& obj)
			{
				return (std::shared_ptr<Opaque>)obj;
			}

			static std::shared_ptr<T> FromObject(const Object& obj)
			{
				auto opaque = (std::shared_ptr<Opaque>)obj;
				return Utils::checked_dynamic_pointer_cast<T>(move(opaque));
			}
	};

	template <typename T>
	class CustomObjectConverter<const T&, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		public:
			static const T& FromObject(const Object& obj)
			{
				// TODO: This will result in a use-after-free on client if this is the first time the Opaque has been used beyond as a stub. Fix.
				return *((std::shared_ptr<T>)obj);
			}
	};

	template <typename T>
	class CustomObjectConverter<T&, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		public:
			static T& FromObject(const Object& obj)
			{
				// TODO: This will result in a use-after-free on client if this is the first time the Opaque has been used beyond as a stub. Fix.
				return *((std::shared_ptr<T>)obj);
			}
	};

	template <typename Key, typename Hash>
	class CustomObjectConverter<std::unordered_multiset<Key, Hash>>
	{
		public:
			static Object ToObject(const std::unordered_multiset<Key, Hash>& obj)
			{
				return std::unordered_multiset<Object>(obj.begin(), obj.end());
			}

			static std::unordered_multiset<Key, Hash> FromObject(const Object& obj)
			{
				auto mutlisetOfObjects = (std::unordered_multiset<Object>)obj;

				return
					std::unordered_multiset<Key, Hash>
					(
						mutlisetOfObjects.begin(),
						mutlisetOfObjects.end()
					);
			}
	};

	template <typename Key, typename Hash>
	class CustomObjectConverter<std::unordered_set<Key, Hash>>
	{
		public:
			static Object ToObject(const std::unordered_set<Key, Hash>& obj)
			{
				return std::unordered_multiset<Object>(obj.begin(), obj.end());
			}

			static std::unordered_set<Key, Hash> FromObject(const Object& obj)
			{
				auto mutlisetOfObjects = (std::unordered_multiset<Object>)obj;

				// Verify set.
				for (auto iter = mutlisetOfObjects.begin(); iter != mutlisetOfObjects.end(); iter = mutlisetOfObjects.equal_range(*iter).second)
				{
					if (mutlisetOfObjects.count(*iter) > 1)
						throw std::bad_cast();
				}

				return
					std::unordered_set<Key, Hash>
					(
						mutlisetOfObjects.begin(),
						mutlisetOfObjects.end()
					);
			}
	};

	template <typename Key, typename Compare>
	class CustomObjectConverter<std::multiset<Key, Compare>>
	{
		public:
			static Object ToObject(const std::multiset<Key, Compare>& obj)
			{
				return std::unordered_multiset<Object>(obj.begin(), obj.end());
			}

			static std::multiset<Key, Compare> FromObject(const Object& obj)
			{
				const auto& mutlisetOfObjects = (std::unordered_multiset<Object>)obj;
				return std::multiset<Key, Compare>(mutlisetOfObjects.begin(), mutlisetOfObjects.end());
			}
	};

	template <typename Key, typename Compare>
	class CustomObjectConverter<std::set<Key, Compare>>
	{
		public:
			static Object ToObject(const std::set<Key, Compare>& obj)
			{
				return std::unordered_multiset<Object>(obj.begin(), obj.end());
			}

			static std::set<Key, Compare> FromObject(const Object& obj)
			{
				auto mutlisetOfObjects = (std::unordered_multiset<Object>)obj;

				// Verify set.
				for (auto iter = mutlisetOfObjects.begin(); iter != mutlisetOfObjects.end(); iter = mutlisetOfObjects.equal_range(*iter).second)
				{
					if (mutlisetOfObjects.count(*iter) > 1)
						throw std::bad_cast();
				}

				return
					std::set<Key, Compare>
					(
						mutlisetOfObjects.begin(),
						mutlisetOfObjects.end()
					);
			}
	};
}

#endif
