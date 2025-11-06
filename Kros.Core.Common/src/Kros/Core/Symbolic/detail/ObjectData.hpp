#include "ObjectEncodingType.hpp"
#include "ObjectDataMeta.hpp"

#ifndef Kros_Core_Symbolic_detail_ObjectData_hpp
#define Kros_Core_Symbolic_detail_ObjectData_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "ObjectDataView.hpp"

namespace Kros::Core
{
	class Object;
	class Symbol;
}

namespace Kros::Core::detail
{
	struct ObjectData
	{
		ObjectEncodingType Type;

		// TODO: small_vector
		std::vector<uint8_t> CanonicalEncoded;

		ObjectDataMeta Meta;

		ObjectData();
		ObjectData(ObjectEncodingType type);
		ObjectData(ObjectEncodingType type, std::vector<uint8_t> canonicalEncoded);
		ObjectData(ObjectEncodingType type, std::vector<uint8_t> canonicalEncoded, ObjectDataMeta meta);
		ObjectData(ObjectEncodingType type, Utils::array_view<uint8_t> canonicalEncoded);
		ObjectData(ObjectEncodingType type, Symbol canonicalField, Object canonicalFieldValue);

		ObjectData(ObjectDataView other);

		operator ObjectDataView() const;

		bool HasMemberOverride(Symbol field) const;
		Object GetMemberOverride(Symbol field) const;
	};

	inline ObjectData::ObjectData() :
		ObjectData(ObjectPrimitiveType::Null)
	{
	}

	inline ObjectData::ObjectData(ObjectEncodingType type) :
		Type(type)
	{
	}

	inline ObjectData::ObjectData(ObjectEncodingType type, std::vector<uint8_t> canonicalEncoded) :
		Type(std::move(type)),
		CanonicalEncoded(std::move(canonicalEncoded))
	{
	}

	inline ObjectData::ObjectData(ObjectEncodingType type, std::vector<uint8_t> canonicalEncoded, ObjectDataMeta meta) :
		Type(std::move(type)),
		CanonicalEncoded(std::move(canonicalEncoded)),
		Meta(std::move(meta))
	{
	}

	inline ObjectData::ObjectData(ObjectEncodingType type, Utils::array_view<uint8_t> canonicalEncoded) :
		Type(std::move(type)),
		CanonicalEncoded(canonicalEncoded.begin(), canonicalEncoded.end())
	{
	}

	inline ObjectData::ObjectData(ObjectDataView other) :
		Type(other.Type),
		CanonicalEncoded(other.CanonicalEncoded.begin(), other.CanonicalEncoded.end()),
		Meta(*other.Meta)
	{
	}

	inline ObjectData::operator ObjectDataView() const
	{
		return
			ObjectDataView
			{
				Type,
				Utils::array_view<uint8_t>(CanonicalEncoded.data(), CanonicalEncoded.size()),
				&Meta
			};
	}
}

#endif
