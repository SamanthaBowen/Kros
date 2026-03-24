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

#ifndef Kros_Core_Symbolic_detail_Serializers_Opaque_hpp
#define Kros_Core_Symbolic_detail_Serializers_Opaque_hpp

#include <memory>
#include <vector>
#include <Kros/Utils/array_view.hpp>
#include <Kros/Utils/Casts.hpp>

#include "Base.hpp"

#include "Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueStub.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueConstructor.hpp"

namespace Kros::Core
{
	class Opaque;
	class OpaqueProcFunc;
	struct OpaqueProc;
	class OpaqueClassInfo;
	class OpaqueClassInit;
	class OpaqueConstructorFunc;
}

namespace Kros::Core::detail
{
	template <>
	struct Serializer<OpaqueAccess>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static OpaqueAccess Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueAccess obj);
	};

	template <>
	struct Serializer<OpaqueStub>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static OpaqueStub Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueStub obj);
	};

	template <>
	struct Serializer<std::shared_ptr<Opaque>>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static std::shared_ptr<Opaque> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, std::shared_ptr<Opaque> obj);
	};

	template <>
	struct Serializer<Opaque*>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Opaque* Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, Opaque* obj);
	};

	template <typename T>
	struct Serializer<std::shared_ptr<T>, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
		{
			return Serializer<std::shared_ptr<Opaque>>::Skip(data, meta, outMeta);
		}

		inline static std::shared_ptr<T> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			return Utils::checked_dynamic_pointer_cast<T>(Serializer<std::shared_ptr<Opaque>>::Read(data, meta));
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, std::shared_ptr<T> obj)
		{
			Serializer<std::shared_ptr<Opaque>>::Write(data, meta, obj);
		}
	};

	template <typename T>
	struct Serializer<T*, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		inline static T* Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			return Utils::checked_dynamic_cast<T>(Serializer<Opaque*>::Read(data, meta));
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, T* obj)
		{
			Serializer<Opaque*>::Write(data, meta, obj);
		}
	};

	template <>
	struct Serializer<OpaqueProcFunc>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static OpaqueProcFunc Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueProcFunc& obj);
	};

	template <>
	struct Serializer<OpaqueProc>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static OpaqueProc Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueProc& obj);
	};

	template <>
	struct Serializer<OpaqueConstructorFunc>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static OpaqueConstructorFunc Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueConstructorFunc& obj);
	};

	template <>
	struct Serializer<OpaqueClassInfo>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static OpaqueClassInfo Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueClassInfo& obj);
	};
}

#endif
