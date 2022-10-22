#ifndef Kros_Core_Symbolic_detail_Serializers_Opaque_hpp
#define Kros_Core_Symbolic_detail_Serializers_Opaque_hpp

#include <memory>
#include <vector>
#include <Kros/Utils/array_view.hpp>
#include <Kros/Utils/Casts.hpp>

#include "Base.hpp"

#include "Kros/Core/Symbolic/detail/OpaqueStub.hpp"

namespace Kros::Core
{
	class Opaque;
	class OpaqueProcFunc;
	class OpaqueClassInfo;
}

namespace Kros::Core::detail
{
	template <>
	struct Serializer<std::shared_ptr<Opaque>>
	{
		static std::shared_ptr<Opaque> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, std::shared_ptr<Opaque> obj);
	};

	template <>
	struct Serializer<Opaque*>
	{
		static Opaque* Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, Opaque* obj);
	};

	template <typename T>
	struct Serializer<std::shared_ptr<T>, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		inline static std::shared_ptr<T> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			return Utils::checked_dynamic_pointer_cast<T>(Serializer<std::shared_ptr<Opaque>>::Read(data, extra));
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, std::shared_ptr<T> obj)
		{
			Serializer<std::shared_ptr<Opaque>>::Write(data, extra, obj);
		}
	};

	template <>
	struct Serializer<OpaqueProcFunc>
	{
		static OpaqueProcFunc Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const OpaqueProcFunc& obj);
	};

	template <>
	struct Serializer<OpaqueClassInfo>
	{
		static OpaqueClassInfo Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const OpaqueClassInfo& obj);
	};
}

#endif
