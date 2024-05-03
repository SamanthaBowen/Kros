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
	class OpaqueProc;
	class OpaqueClassInfo;
	class OpaqueClassInit;
	class OpaqueConstructorFunc;
}

namespace Kros::Core::detail
{
	template <>
	struct Serializer<OpaqueAccess>
	{
		static OpaqueAccess Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueAccess obj);
	};

	template <>
	struct Serializer<OpaqueStub>
	{
		static OpaqueStub Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueStub obj);
	};

	template <>
	struct Serializer<std::shared_ptr<Opaque>>
	{
		static std::shared_ptr<Opaque> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, std::shared_ptr<Opaque> obj);
	};

	template <>
	struct Serializer<Opaque*>
	{
		static Opaque* Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, Opaque* obj);
	};

	template <typename T>
	struct Serializer<std::shared_ptr<T>, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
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
		static OpaqueProcFunc Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueProcFunc& obj);
	};

	template <>
	struct Serializer<OpaqueProc>
	{
		static OpaqueProc Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueProc& obj);
	};

	template <>
	struct Serializer<OpaqueConstructorFunc>
	{
		static OpaqueConstructorFunc Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueConstructorFunc& obj);
	};

	template <>
	struct Serializer<OpaqueConstructor>
	{
		static OpaqueConstructor Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueConstructor& obj);
	};

	template <>
	struct Serializer<OpaqueClassInfo>
	{
		static OpaqueClassInfo Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueClassInfo& obj);
	};
}

#endif
