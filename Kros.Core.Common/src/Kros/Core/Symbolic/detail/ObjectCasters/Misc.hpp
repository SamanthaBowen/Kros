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

#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Misc_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Misc_hpp

#include <variant>
#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "Kros/Core/Symbolic/MapEntry.hpp"
#include "Kros/Core/Symbolic/Nullable.hpp"

#include "Base.hpp"

namespace Kros::Core
{
	class Object;
	class Void;
	class RootObject;
}

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<Void>
	{
		static bool Is(const Object& obj);
		static Object ToObject(Void val);
		static Void FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<std::nullptr_t>
	{
		static bool Is(const Object& obj);
		static Object ToObject(std::nullptr_t val);
		static std::nullptr_t FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<RootObject>
	{
		static bool Is(const Object& obj);
		static Object ToObject(RootObject val);
		static RootObject FromObject(const Object& obj);
	};

	template <typename T>
	struct ObjectCaster<Nullable<T>>
	{
		inline static bool Is(const Object& obj)
		{
			return ObjectCaster<T>::Is(obj) or ObjectCaster<std::nullptr_t>::Is(obj);
		}

		static Object ToObject(const Nullable<T>& val);

		inline static Nullable<T> FromObject(const Object& obj)
		{
			if (ObjectCaster<std::nullptr_t>::Is(obj))
				return ObjectCaster<std::nullptr_t>::FromObject(obj);
			else
				return ObjectCaster<T>::FromObject(obj);
		}
	};

	template <typename K, typename V>
	struct ObjectCaster<MapEntry<K, V>>
	{
		static bool Is(const Object& obj);
		static Object ToObject(const MapEntry<K, V>& val);
		static MapEntry<K, V> FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<MapEntry<Object, Object>>
	{
		static bool Is(const Object& obj);
		static Object ToObject(const MapEntry<Object, Object>& val);
		static MapEntry<Object, Object> FromObject(const Object& obj);
	};

	template <typename... T>
	struct ObjectCaster<std::variant<T...>>
	{
		private:
			template <typename U0, typename... UR>
			inline static std::variant<T...> FromObjectImpl(const Object& obj)
			{
				if (ObjectCaster<U0>::Is(obj))
					return ObjectCaster<U0>::FromObject(obj);
				else if constexpr (0 < sizeof...(UR))
					return FromObjectImpl<UR...>(obj);
				else
					throw std::bad_cast();
			}
		public:
			inline static bool Is(const Object& obj)
			{
				return (ObjectCaster<T>::Is(obj) or ...);
			}

			inline static std::variant<T...> FromObject(const Object& obj)
			{
				return FromObjectImpl<T...>(obj);
			}

			inline static Object ToObject(const std::variant<T...>& val);
	};

	template <typename T>
	struct ObjectCaster<Utils::value_ptr<T>>
	{
		inline static bool Is(const Object& obj)
		{
			return ObjectCaster<T>::Is(obj);
		}

		static Utils::value_ptr<T> FromObject(const Object& obj);
		static Object ToObject(const Utils::value_ptr<T>& val);
	};
}

#include "Kros/Core/Symbolic/Object.hpp"

namespace Kros::Core::detail
{
	template <typename T>
	inline Object ObjectCaster<Nullable<T>>::ToObject(const Nullable<T>& val)
	{
		if (val.is_notnull())
			return ObjectCaster<T>::ToObject(*val);
		else
			return ObjectCaster<std::nullptr_t>::ToObject(nullptr);
	}

	template <typename K, typename V>
	inline bool ObjectCaster<MapEntry<K, V>>::Is(const Object& obj)
	{
		if (ObjectCaster<MapEntry<Object, Object>>::Is(obj))
		{
			const auto& mapEntry = ObjectCaster<MapEntry<Object, Object>>::FromObject(obj);
			return ObjectCaster<K>::Is(mapEntry.Key) and ObjectCaster<V>::Is(mapEntry.Value);
		}

		return false;
	}

	template <typename K, typename V>
	inline Object ObjectCaster<MapEntry<K, V>>::ToObject(const MapEntry<K, V>& val)
	{
		return ObjectCaster<MapEntry<Object, Object>>::ToObject(val);
	}

	template <typename K, typename V>
	inline MapEntry<K, V> ObjectCaster<MapEntry<K, V>>::FromObject(const Object& obj)
	{
		auto mapEntry = ObjectCaster<MapEntry<Object, Object>>::FromObject(obj);

		return { ObjectCaster<K>::FromObject(std::move(mapEntry.Key)), ObjectCaster<V>::FromObject(std::move(mapEntry.Value)) };
	}

	template <typename... T>
	inline Object ObjectCaster<std::variant<T...>>::ToObject(const std::variant<T...>& val)
	{
		return std::visit([](const auto& v) { return ObjectCaster<std::decay_t<decltype(v)>>::ToObject(v); }, val);
	}

	template <typename T>
	inline Utils::value_ptr<T> ObjectCaster<Utils::value_ptr<T>>::FromObject(const Object& obj)
	{
		return ObjectCaster<T>::FromObject(obj);
	}

	template <typename T>
	inline Object ObjectCaster<Utils::value_ptr<T>>::ToObject(const Utils::value_ptr<T>& val)
	{
		return ObjectCaster<T>::ToObject(*val);
	}
}

#endif
