#ifndef Kros_Core_Symbolic_detail_Serializers_Opaque_hpp
#define Kros_Core_Symbolic_detail_Serializers_Opaque_hpp

#include <memory>
#include <vector>
#include <Kros/Utils/array_view.hpp>
#include <Kros/Utils/Casts.hpp>

#include "Base.hpp"

#include "Kros/Core/Symbolic/OpaqueAccess.hpp"
#include "Kros/Core/Symbolic/OpaqueStub.hpp"

namespace Kros::Core
{
	class Opaque;
	class OpaqueProcFunc;
	class OpaqueClassInfo;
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

	template <>
	struct Serializer<OpaqueProcFunc>
	{
		static OpaqueProcFunc Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueProcFunc& obj);
	};

	template <>
	struct Serializer<OpaqueClassInfo>
	{
		static OpaqueClassInfo Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueClassInfo& obj);
	};
}

#endif
