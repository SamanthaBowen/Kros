#ifndef Kros_Core_Symbolic_detail_ObjectCaster_hpp
#define Kros_Core_Symbolic_detail_ObjectCaster_hpp

#include <memory>
#include <type_traits>
#include <iostream>

#include <Kros/Utils/Casts.hpp>

#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "Kros/Core/Symbolic/detail/SymbolicTraits/Base.hpp"

namespace Kros::Core
{
	class Opaque;
}

namespace Kros::Core::detail
{
	template <typename T, typename Enable = void>
	struct is_castable_to_object :
		public std::false_type
	{
	};

	template <typename T>
	struct is_castable_to_object
	<
		T,
		std::void_t<decltype(SymbolicTraits<T>::ToData(std::declval<T>()))>
	> :
		public std::true_type
	{
	};

	template <typename T, typename Enable = void>
	struct is_castable_from_object :
		public std::false_type
	{
	};

	template <typename T>
	struct is_castable_from_object
	<
		T,
		std::void_t<decltype(SymbolicTraits<T>::FromData(std::declval<ObjectData>()))>
	> :
		public std::true_type
	{
	};

	template <typename T, typename Enable = void>
	struct has_full_symbolic_traits :
		public std::bool_constant<is_castable_to_object<T>::value and is_castable_from_object<T>::value>
	{
	};

	template <typename T, typename Enabled>
	class ObjectCaster;

	template <typename T>
	class ObjectCaster
	<
		T,
		std::enable_if_t<has_full_symbolic_traits<T>::value>
	>
	{
		public:
			// TODO:
			/*
			inline static bool Is(const Object& obj)
			{
				return SymbolicTraits<T>::Is(obj.mData);
			}
			*/

			inline static Object ToObject(const T& val)
			{
				return Object(SymbolicTraits<T>::ToData(val));
			}

			inline static auto FromObject(const Object& obj)
			{
				return SymbolicTraits<T>::FromData(obj.mData);
			}
	};

	template <typename T>
	class ObjectCaster
	<
		T,
		std::enable_if_t<is_castable_to_object<T>::value and !is_castable_from_object<T>::value>
	>
	{
	public:
		// TODO:
		/*
		inline static bool Is(const Object& obj)
		{
			return SymbolicTraits<T>::Is(obj.mData);
		}
		*/

		inline static Object ToObject(const T& val)
		{
			return Object(SymbolicTraits<T>::ToData(val));
		}
	};

	template <>
	class ObjectCaster<Object, void>
	{
		public:
			inline static bool Is(const Object& obj)
			{
				return true;
			}

			inline static const Object& ToObject(const Object& val) { return val; }
			inline static Object& ToObject(Object& val) { return val; }
			inline static Object&& ToObject(Object&& val) { return std::move(val); }

			inline static const Object& FromObject(const Object& obj) { return obj; }
			inline static Object& FromObject(Object& obj) { return obj; }
			inline static Object&& FromObject(Object&& obj) { return std::move(obj); }
	};

	/*
	template <typename T>
	class ObjectCaster<std::shared_ptr<T>, std::enable_if_t<std::is_base_of_v<Opaque, T> and !std::is_same_v<Opaque, T>>>
	{
		public:
			static Object ToObject(const std::shared_ptr<T>& obj)
			{
				return (std::shared_ptr<Opaque>)obj;
			}

			static std::shared_ptr<T> FromObject(const Object& obj)
			{
				auto opaque = object_cast<std::shared_ptr<Opaque>>(obj);
				return Utils::checked_dynamic_pointer_cast<T>(std::move(opaque));
			}
	};
	*/

	template <typename T>
	class ObjectCaster<const T&, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		public:
			static const T& FromObject(const Object& obj)
			{
				// TODO: This will result in a use-after-free on client if this is the first time the Opaque has been used beyond as a stub. Fix.
				return *object_cast<std::shared_ptr<T>>(obj);
			}
	};

	template <typename T>
	class ObjectCaster<T&, std::enable_if_t<!std::is_const_v<T> and std::is_base_of_v<Opaque, T>>>
	{
		public:
			static T& FromObject(const Object& obj)
			{
				// TODO: This will result in a use-after-free on client if this is the first time the Opaque has been used beyond as a stub. Fix.
				return *object_cast<std::shared_ptr<T>>(obj);
			}
	};
}

#include "Kros/Core/Symbolic/detail/SymbolicTraits/Collections.hpp"

namespace Kros::Core::detail
{
	template <typename T>
	class ObjectCaster<std::vector<T>, std::enable_if_t<!std::is_same_v<T, Object>>>
	{
		public:
			inline static Object ToObject(const std::vector<T>& obj)
			{
				return std::vector<Object>(obj.begin(), obj.end());
			}

			inline static std::vector<T> FromObject(const Object& obj)
			{
				auto vectorOfObjects = object_cast<std::vector<Object>>(obj);

				return
					std::vector<T>
					(
						vectorOfObjects.begin(),
						vectorOfObjects.end()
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
	class ObjectCaster<std::unordered_multiset<Key, Hash>, std::enable_if_t<!std::is_same_v<Key, Object>>>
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
						mutlisetOfObjects.begin(),
						mutlisetOfObjects.end()
					);
			}
	};

	template <typename Key, typename Hash>
	class ObjectCaster<std::unordered_set<Key, Hash>, std::enable_if_t<!std::is_same_v<Key, Object>>>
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
						mutlisetOfObjects.begin(),
						mutlisetOfObjects.end()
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
				return std::multiset<Key, Compare>(mutlisetOfObjects.begin(), mutlisetOfObjects.end());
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
						mutlisetOfObjects.begin(),
						mutlisetOfObjects.end()
					);
			}
	};
}

#include "Kros/Core/Symbolic/detail/SymbolicTraits.hpp"

#endif
