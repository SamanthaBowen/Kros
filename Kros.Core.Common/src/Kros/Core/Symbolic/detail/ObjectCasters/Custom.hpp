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

#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Custom_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Custom_hpp

#include "Base.hpp"
#include "Kros/Core/Symbolic/detail/ClassManager.hpp"
#include "Kros/Core/Symbolic/SymbolicTraits.hpp"

namespace Kros::Core
{
	class Opaque;
}

namespace Kros::Core::detail
{
	template <typename T>
	class ObjectCaster
	<
		T,
		std::enable_if_t
		<
			std::is_convertible_v<decltype(SymbolicTraits<T>::GetType()), DataClass> and
			std::is_convertible_v<decltype(SymbolicTraits<T>::GetCanonicalFieldValue(std::declval<T>(), std::declval<Symbol>())), Object> and
			std::is_convertible_v<decltype(SymbolicTraits<T>::InstanceFromCanonical(std::declval<Symbol>(), std::declval<Object>())), T>
		>
	>
	{
		public:
			inline static bool Is(const Object& obj)
			{
				return obj.Is(SymbolicTraits<T, void>::GetType());
			}

			inline static Object ToObject(const T& val)
			{
				const DataClass& type = SymbolicTraits<T>::GetType();
				const auto& canonicalField = type.GetPreferredCanonicalField();
				return Object(type, canonicalField, SymbolicTraits<T>::GetCanonicalFieldValue(val, canonicalField));
			}

			inline static T FromObject(const Object& obj)
			{
				const DataClass& type = SymbolicTraits<T>::GetType();
				const auto& canonicalField = type.GetPreferredCanonicalField();
				return SymbolicTraits<T>::InstanceFromCanonical(canonicalField, obj.GetMemberOverride(canonicalField));
			}
	};

	template <typename T>
	struct ObjectCaster
	<
		T,
		std::enable_if_t
		<
			std::is_assignable_v<ConceptClass, decltype(SymbolicTraits<T>::GetType())>
		>
	>
	{
		inline static bool Is(const Object& obj)
		{
			return obj.Is(SymbolicTraits<T>::GetType());
		}

		inline static Object ToObject(const T& val)
		{
			return ConceptClassManager::Serialize<T>(val);
		}
	};

	template <typename T>
	struct ObjectCaster
	<
		std::unique_ptr<T>,
		std::enable_if_t
		<
			std::is_convertible_v<decltype(T::symbolic_type()), ConceptClass>
		>
	>
	{
		inline static bool Is(const Object& obj)
		{
			return obj.Is(SymbolicTraits<T>::GetType());
		}

		inline static Object ToObject(const std::unique_ptr<T>& val)
		{
			return ConceptClassManager::Serialize<T>(*val);
		}

		static std::unique_ptr<T> FromObject(const Object& obj)
		{
			return ConceptClassManager::Deserialize<T>(obj);
		}
	};

	OpaqueAccess ObjectCastToOpaqueAccess(const Object& obj);

	template <typename T>
	class ObjectCaster
	<
		T,
		std::enable_if_t
		<
			std::is_assignable_v<OpaqueClass, decltype(SymbolicTraits<T>::GetType())> and
			std::is_assignable_v<std::shared_ptr<Opaque>, decltype(SymbolicTraits<T>::GetOpaque(std::declval<T>()))> and
			std::is_assignable_v<T, decltype(SymbolicTraits<T>::InstanceFromOpaque(std::declval<std::shared_ptr<Opaque>>()))>
		>
	>
	{
		public:
			inline static bool Is(const Object& obj)
			{
				return obj.Is(SymbolicTraits<T>::GetType());
			}

			inline static Object ToObject(const T& val);
			inline static T FromObject(const Object& obj);
	};

	template <typename T>
	class ObjectCaster
	<
		T,
		std::enable_if_t
		<
			std::is_assignable_v
			<
				Object,
				decltype
				(
					ObjectCaster
					<
						std::decay_t<decltype(SymbolicTraits<T>::GetObjectCastableValue(std::declval<T>()))>
					>::ToObject(SymbolicTraits<T>::GetObjectCastableValue(std::declval<T>()))
				)
			> and
			std::is_assignable_v
			<
				T,
				decltype
				(
					ObjectCaster
					<
						std::decay_t<decltype(SymbolicTraits<T>::GetObjectCastableValue(std::declval<T>()))>
					>::FromObject(std::declval<Object>())
				)
			>
		>
	>
	{
		private:
			using IntermediateType = std::decay_t<decltype(SymbolicTraits<T>::GetObjectCastableValue(std::declval<T>()))>;
		public:
			inline static bool Is(const Object& obj)
			{
				return ObjectCaster<IntermediateType>::Is(obj);
			}

			inline static Object ToObject(const T& val)
			{
				return ObjectCaster<IntermediateType>::ToObject(val);
			}

			inline static T FromObject(const Object& obj)
			{
				return ObjectCaster<IntermediateType>::FromObject(obj);
			}
	};
}

#include <Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp>

namespace Kros::Core::detail
{
	template <typename T>
	inline Object ObjectCaster
	<
		T,
		std::enable_if_t
		<
			std::is_assignable_v<OpaqueClass, decltype(SymbolicTraits<T>::GetType())> and
			std::is_assignable_v<std::shared_ptr<Opaque>, decltype(SymbolicTraits<T>::GetOpaque(std::declval<T>()))> and
			std::is_assignable_v<T, decltype(SymbolicTraits<T>::InstanceFromOpaque(std::declval<std::shared_ptr<Opaque>>()))>
		>
	>::ToObject(const T& val)
	{
		return SymbolicTraits<T>::GetOpaque(val);
	}

	template <typename T>
	inline T ObjectCaster
	<
		T,
		std::enable_if_t
		<
			std::is_assignable_v<OpaqueClass, decltype(SymbolicTraits<T>::GetType())> and
			std::is_assignable_v<std::shared_ptr<Opaque>, decltype(SymbolicTraits<T>::GetOpaque(std::declval<T>()))> and
			std::is_assignable_v<T, decltype(SymbolicTraits<T>::InstanceFromOpaque(std::declval<std::shared_ptr<Opaque>>()))>
		>
	>::FromObject(const Object& obj)
	{
		auto opaqueAccess = ObjectCastToOpaqueAccess(obj);

		if (!opaqueAccess.GetClass().SubtypeOf(SymbolicTraits<T>::GetType()))
			throw std::invalid_argument("Type mismatch.");
		
		return SymbolicTraits<T>::InstanceFromOpaque(opaqueAccess.GetOpaque());
	}
}

#endif
