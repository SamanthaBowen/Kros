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

#ifndef Kros_Aux_X11_KeySymbol_hpp
#define Kros_Aux_X11_KeySymbol_hpp

namespace Kros::Aux::X11
{
	enum class KeySymbolCategory :
		uint8_t
	{
		Speical,	// [0x00_00_00_00, 0x00_FF_FF_FF]
		Latin1,		// [0x0020, 0x007E] and [0x00A0, 0x00FF]
		Unicode,	// [0x01_0001_00, 0x01_10FF_FF]
		Function,	// [0x0000_FD_00, 0x0000_FF_FF]
		Vendor,		// [0x10_000000, 0x1F_FFFFFF]
		Legacy,		// [0x0000_01_00, 0x0000_13_FF] and [0x0000_20_00, 0x0000_20_FF]
		Unknown,
	};

	enum class KeySymbolFunctionSubcategory :
		uint8_t
	{
		Keyboard		= 255,
		KkbExtension	= 254, // TODO: This should be Xkb, not Kkb.
		Ibm3270			= 253,
	};

	enum class KeySymbolVendorSubcategory :
		uint8_t
	{
		General,
		Keypad		// [0x1_100_0000, 0x1_100_FFFF]
	};

	enum class KeySymbolLegacySubcategory :
		uint8_t
	{
		Latin2		= 1,	// [0x0000_01_00, 0x0000_01_FF]
		Latin3		= 2,
		Latin4		= 3,
		Kana		= 4,
		Arabic		= 5,
		Cyrillic	= 6,
		Greek		= 7,
		Technical	= 8,
		Special		= 9,
		Publishing	= 10,
		Apl			= 11,
		Hebrew		= 12,
		Thai		= 13,
		Korean		= 14,
		Latin5		= 15,
		Latin6		= 16,
		Latin7		= 17,
		Latin8		= 18,
		Latin9		= 19,
		Currency	= 32,
	};

	/*!
		\brief Represents an X11 ID of a logical keyboard key, such as "=" and "+".
	*/
	class KeySymbol
	{
		public:
			static const KeySymbol NoSymbol;
			static const KeySymbol VoidSymbol;

			constexpr explicit KeySymbol(uint32_t value);

			// TODO: Conversion to Aux.Input.Component/Aux.Input.Path.

			constexpr explicit operator uint32_t() const;
			constexpr explicit operator uint32_t &();

			constexpr bool operator ==(KeySymbol rhs) const;

			constexpr KeySymbolCategory GetCategory() const;
			constexpr char32_t GetUnicodeCodepoint() const;
		private:
			uint32_t mValue;
	};

	inline constexpr KeySymbol::KeySymbol(uint32_t value) :
		mValue(value)
	{
	}

	constexpr KeySymbol KeySymbol::NoSymbol { 0x00'000000 };
	constexpr KeySymbol KeySymbol::VoidSymbol { 0x00'FFFFFF };

	inline constexpr KeySymbol::operator uint32_t() const
	{
		return mValue;
	}

	inline constexpr KeySymbol::operator uint32_t &()
	{
		return mValue;
	}

	inline constexpr bool KeySymbol::operator ==(KeySymbol rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr KeySymbolCategory KeySymbol::GetCategory() const
	{
		if ((*this == NoSymbol) or (*this == VoidSymbol))
			return KeySymbolCategory::Speical;
		else if ((0x20 <= mValue) and (mValue <= 0x7E))
			return KeySymbolCategory::Latin1;
		else if ((0xA0 <= mValue) and (mValue <= 0xFF))
			return KeySymbolCategory::Latin1;
		else if ((0x01'0001'00 <= mValue) and (mValue <= 0x01'10FF'FF))
			return KeySymbolCategory::Unicode;
		else if ((0x0000'FD'00 <= mValue) and (mValue <= 0x0000'FF'FF))
			return KeySymbolCategory::Function;
		else if ((0x10'000000 <= mValue) and (mValue <= 0x1F'FFFFFF))
			return KeySymbolCategory::Vendor;
		else if ((0x0000'01'00 <= mValue) and (mValue <= 0x0000'13'FF))
			return KeySymbolCategory::Legacy;
		else if ((0x0000'20'00 <= mValue) and (mValue <= 0x0000'20'FF))
			return KeySymbolCategory::Legacy;
		else
			return KeySymbolCategory::Unknown;
	}

	inline constexpr char32_t KeySymbol::GetUnicodeCodepoint() const
	{
		switch (GetCategory())
		{
			case KeySymbolCategory::Latin1:
				return char32_t(mValue);
			case KeySymbolCategory::Unicode:
				return char32_t(mValue - 0x01'000000);
			case KeySymbolCategory::Legacy:
				throw std::logic_error("Maybe Internal Kros Error: No support yet for converting Legacy Symbols to Unicode codepoints.");
			default:
				throw std::logic_error("Does not have an associated Unicode codepoint.");
		}
	}
}

#endif
