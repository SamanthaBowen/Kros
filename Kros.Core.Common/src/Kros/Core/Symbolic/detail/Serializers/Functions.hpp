#ifndef Kros_Core_Symbolic_detail_Serializers_Functions_hpp
#define Kros_Core_Symbolic_detail_Serializers_Functions_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"

namespace Kros::Core
{
	class Lambda;
	class IntrinsicFunc;
	struct ReturnProc;
}

namespace Kros::Core::detail
{
	template <>
	struct Serializer<Lambda>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Lambda Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Lambda& obj);
	};

	template <>
	struct Serializer<IntrinsicFunc>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static IntrinsicFunc Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const IntrinsicFunc& obj);
	};

	template <>
	struct Serializer<ReturnProc>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static ReturnProc Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const ReturnProc& obj);
	};
}

#endif
