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

#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Opaques_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Opaques_hpp

#include <Kros/Utils/Casts.hpp>

#include "Base.hpp"

namespace Kros::Core
{
	class Constructor;
	class ConcreteConstructor;
	class OpaqueConcreteConstructor;
	class OpaqueAccess;
	class OpaqueStub;
	class Opaque;
}

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<OpaqueAccess>
	{
		static bool Is(const Object& obj);
		static OpaqueAccess FromObject(const Object &obj);
		static Object ToObject(const OpaqueAccess& val);
	};

	template <>
	struct ObjectCaster<OpaqueStub>
	{
		static bool Is(const Object& obj);
		static OpaqueStub FromObject(const Object &obj);
		static Object ToObject(const OpaqueStub& val);
	};

	template <>
	struct ObjectCaster<std::shared_ptr<Opaque>>
	{
		static bool Is(const Object& obj);
		static std::shared_ptr<Opaque> FromObject(const Object &obj);
		static Object ToObject(const std::shared_ptr<Opaque>& val);
	};

	template <>
	struct ObjectCaster<Opaque*>
	{
		inline static bool Is(const Object& obj);
		static Object ToObject(Opaque* val);
	};

	template <>
	struct ObjectCaster<Constructor>
	{
		static bool Is(const Object& obj);
		static Constructor FromObject(const Object &obj);
		static Object ToObject(const Constructor& val);
	};

	template <>
	struct ObjectCaster<ConcreteConstructor>
	{
		static bool Is(const Object& obj);
		static ConcreteConstructor FromObject(const Object &obj);
		static Object ToObject(const ConcreteConstructor& val);
	};

	template <>
	struct ObjectCaster<OpaqueConcreteConstructor>
	{
		static bool Is(const Object& obj);
		static OpaqueConcreteConstructor FromObject(const Object &obj);
		static Object ToObject(const OpaqueConcreteConstructor& val);
	};

	template <typename T>
	struct ObjectCaster<std::shared_ptr<T>, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		inline static bool Is(const Object& obj)
		{
			return dyanmic_pointer_cast<T>(ObjectCaster<std::shared_ptr<Opaque>>::FromObject(obj));
		}

		inline static std::shared_ptr<T> FromObject(const Object &obj)
		{
			return Utils::checked_dynamic_pointer_cast<T>(ObjectCaster<std::shared_ptr<Opaque>>::FromObject(obj));
		}

		static Object ToObject(const std::shared_ptr<T>& val);
	};

	template <typename T>
	struct ObjectCaster<T*, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		static bool Is(const Object& obj)
		{
			return ObjectCaster<std::shared_ptr<T>>::Is(obj);
		}

		static Object ToObject(T* val);
	};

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

#include "Kros/Core/Symbolic/Object.hpp"

namespace Kros::Core::detail
{
	template <typename T>
	inline Object ObjectCaster<std::shared_ptr<T>, std::enable_if_t<std::is_base_of_v<Opaque, T>>>::ToObject(const std::shared_ptr<T>& val)
	{
		return ObjectCaster<OpaqueAccess>::ToObject(val);
	}

	template <typename T>
	inline Object ObjectCaster<T*, std::enable_if_t<std::is_base_of_v<Opaque, T>>>::ToObject(T* val)
	{
		return ObjectCaster<Opaque*>::ToObject(val);
	}
}

#endif
