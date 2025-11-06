#ifndef Kros_Core_Symbolic_Object_hpp
#define Kros_Core_Symbolic_Object_hpp

#include "detail/Object.hpp"
#include "Kros/Core/Symbolic/detail/ObjectCaster.hpp"

namespace Kros::Core
{
	template <typename T>
	auto object_cast(const Object& obj) -> decltype(detail::ObjectCaster<T>::FromObject(std::declval<const Object&>()))
	{
		return detail::ObjectCaster<T>::FromObject(obj);
	}

	template <typename T>
	auto object_cast(Object&& obj) -> decltype(detail::ObjectCaster<T>::FromObject(std::declval<Object&&>()))
	{
		return detail::ObjectCaster<T>::FromObject(std::move(obj));
	}

	template <typename T>
	inline Object::Object(const T& other) :
		Object(detail::ObjectCaster<std::decay_t<T>>::ToObject(other))
	{
	}

	template <typename T>
	inline Object::Object(T&& other) :
		Object(detail::ObjectCaster<std::decay_t<T>>::ToObject(std::move(other)))
	{
	}

	template <typename T>
	inline Object::Object(const std::vector<T>& other) :
		Object(detail::ObjectCaster<std::vector<T>>::ToObject(other))
	{
	}

	template <typename... T>
	inline Object::Object(const std::tuple<T...>& other) :
		Object(detail::ObjectCaster<std::tuple<T...>>::ToObject(other))
	{
	}

	template <typename Key, typename Hash>
	inline Object::Object(const std::unordered_multiset<Key, Hash>& other) :
		Object(detail::ObjectCaster<std::unordered_multiset<Key, Hash>>::ToObject(other))
	{
	}

	template <typename Key, typename Hash>
	inline Object::Object(const std::unordered_set<Key, Hash>& other) :
		Object(detail::ObjectCaster<std::unordered_set<Key, Hash>>::ToObject(other))
	{
	}

	template <typename Key, typename Compare>
	inline Object::Object(const std::multiset<Key, Compare>& other) :
		Object(detail::ObjectCaster<std::multiset<Key, Compare>>::ToObject(other))
	{
	}

	template <typename Key, typename Compare>
	inline Object::Object(const std::set<Key, Compare>& other) :
		Object(detail::ObjectCaster<std::set<Key, Compare>>::ToObject(other))
	{
	}

	template <typename T, typename Enabled>
	inline Object::Object(const std::shared_ptr<T>& other) :
		Object(std::static_pointer_cast<Opaque>(other))
	{
	}

	template <typename T>
	inline Object::Object(const Nullable<T>& other) :
		Object(detail::ObjectCaster<Nullable<T>>::ToObject(other))
	{
	}
}

namespace Kros::Core
{
	template <typename T>
	inline bool Object::Is() const
	{
		return detail::ObjectCaster<T>::Is(mData);
	}
}

#endif
