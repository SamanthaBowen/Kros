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

#ifndef Kros_Core_Symbolic_detail_ObjectPrimitiveType_hpp
#define Kros_Core_Symbolic_detail_ObjectPrimitiveType_hpp

namespace Kros::Core::detail
{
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
		IntrinsicFunc			= 0x60,

		// Structures
		Struct					= 0x70,

		// Opaques
		Opaque					= 0x80,
		OpaqueStub				= 0x81,
		OpaqueClassInfo			= 0x82,
		OpaqueProc				= 0x83,

		// Collections
		List					= 0x90,
		Multiset				= 0x91,

		// Reflection
		Interface				= 0xA0,
		Subsymbol				= 0xA1,
		InterfaceDefinition		= 0xA2,
		SymbolDefinition		= 0xA3,

		// Resources
		Uuid					= 0xB0,

		// Text
		TextCodepoint			= 0xC0,
		Text					= 0xC1,

		// Misc
		RootObject				= 0xD0,
		Null					= 0xD1,
		MapEntry				= 0xD2,

		// Custom
		CustomFiatDataClass		= 0xF0,
		CustomOtherDataClass	= 0xFF,
	};
}

#endif
