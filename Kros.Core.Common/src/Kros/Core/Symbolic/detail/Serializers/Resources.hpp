#ifndef Kros_Core_Symbolic_detail_Serializers_Resources_hpp
#define Kros_Core_Symbolic_detail_Serializers_Resources_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include <boost/uuid/uuid.hpp>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct Serializer<boost::uuids::uuid>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static boost::uuids::uuid Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, boost::uuids::uuid obj);
	};
}

#endif
