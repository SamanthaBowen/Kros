#include "Kros/Core/Symbolic/DataClass.hpp"

#ifndef Kros_Core_Symbolic_detail_ObjectEncodingType_hpp
#define Kros_Core_Symbolic_detail_ObjectEncodingType_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

namespace Kros::Core::detail
{
	struct ObjectDataMeta;
	struct ObjectDataView;

	enum class ObjectPrimitiveType :
		uint8_t
	{
		// Basic
		Void					= 0x00,
		Bool					= 0x01,

		// Unsigned or Signed Fixed-Width Integer
		UInt7					= 0x10,
		UInt15					= 0x11,
		UInt31					= 0x12,
		UInt63					= 0x13,

		// Unsigned Fixed-Width Integer
		UInt8					= 0x20,
		UInt16					= 0x21,
		UInt32					= 0x22,
		UInt64					= 0x23,

		// Signed Fixed-Width Integer
		Int8					= 0x30,
		Int16					= 0x31,
		Int32					= 0x32,
		Int64					= 0x33,

		// Other Numeric Types
		ExtendedInteger			= 0x40,

		// Fiat Objects
		FiatConceptClass		= 0x50,
		FiatDataClass			= 0x51,

		// Functions and Procedures
		Lambda					= 0x60,
		IntrinsicFunc			= 0x61,
		ReturnProc				= 0x62,

		// Structures
		Struct					= 0x70,

		// Opaques
		Opaque					= 0x80,
		OpaqueStub				= 0x81,
		OpaqueClassInfo			= 0x82,
		OpaqueProc				= 0x83,
		OpaqueConstructor		= 0x84,

		// Collections
		List					= 0x90,
		Multiset				= 0x91,

		// Reflection
		Interface				= 0xA0,
		Subsymbol				= 0xA1,
		InterfaceDefinition		= 0xA2,
		SymbolDefinition		= 0xA3,
		Access					= 0xA4,
		Apply					= 0xA5,
		Invoke					= 0xA6,
		Literal					= 0xA7,
		Placeholder				= 0xA8,
		ComposeLambda			= 0xA9,
		ComposeList				= 0xAA,
		ComposeStruct			= 0xAB,

		// Misc
		RootObject				= 0xB0,
		Null					= 0xB1,

		// Custom
		CustomFiatDataClass		= 0xF0,
		CustomOtherDataClass	= 0xFF,
	};

	class ObjectEncodingType
	{
		public:
			ObjectEncodingType(ObjectPrimitiveType other);
			ObjectEncodingType(FiatDataClass other);
			ObjectEncodingType(DataClass other);
			// TODO: Cast from DataClass should check if it's a FiatDataClass first.

			ObjectEncodingType(std::in_place_type_t<FiatDataClass> tag, FiatDataClass other);
			ObjectEncodingType(std::in_place_type_t<DataClass> tag, DataClass value);

			bool operator ==(const ObjectEncodingType& rhs) const;
			bool operator !=(const ObjectEncodingType& rhs) const;

			size_t hash_code() const;

			// TODO: Replace return type with std::strong_ordering.
			int arbitrary_compare(const ObjectEncodingType& rhs) const;

			ObjectPrimitiveType GetPrimitiveType() const;
			DataClass GetDataClass() const;

			ObjectData ReadObjectData(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta) const;
			void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, ObjectDataView obj) const;
		private:
			std::variant<ObjectPrimitiveType, FiatDataClass, DataClass> mValue;

			bool GetIsPrimitiveType() const;
	};

	inline bool ObjectEncodingType::operator ==(const ObjectEncodingType& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool ObjectEncodingType::operator !=(const ObjectEncodingType& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t ObjectEncodingType::hash_code() const
	{
		return std::hash<decltype(mValue)>()(mValue);
	}

	inline int ObjectEncodingType::arbitrary_compare(const ObjectEncodingType& rhs) const
	{
		if (GetIsPrimitiveType())
		{
			if (rhs.GetIsPrimitiveType())
			{
				// TODO: Replace with <=>.
				if (GetPrimitiveType() < rhs.GetPrimitiveType())
					return -1;
				else if (GetPrimitiveType() > rhs.GetPrimitiveType())
					return 1;
				else
					return 0;
			}
			else
				return -1;
		}
		else if (rhs.GetIsPrimitiveType())
			return 1;
		else
			return GetDataClass().arbitrary_compare(rhs.GetDataClass());
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::detail::ObjectEncodingType>
	{
		inline size_t operator ()(const Kros::Core::detail::ObjectEncodingType& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
