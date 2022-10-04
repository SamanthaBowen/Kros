#ifndef Kros_Core_Symbolic_detail_Serializers_Opaques_hpp
#define Kros_Core_Symbolic_detail_Serializers_Opaques_hpp

#include <memory>
#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Kros/Core/Symbolic/detail/OpaqueStub.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Base.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Opaque.hpp"

namespace Kros::Core::detail
{
	template <>
	struct Serializer<std::shared_ptr<OpaqueStub>>
	{
		static std::shared_ptr<OpaqueStub> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, std::shared_ptr<OpaqueStub> obj);
	};
}

#endif
