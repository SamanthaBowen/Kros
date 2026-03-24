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

#include "ElementReference.hpp"

#include <type_traits>
#include <Kros/Utils/normalized_int.hpp>

#include <iostream>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi::Scenes;

namespace
{
	template <typename T, typename U, typename Enabled = void>
	struct Cast
	{
		inline constexpr T operator ()(const U& val)
		{
			throw logic_error("Cast between given types not supported.");
		}
	};

	template <typename T, typename U>
	struct Cast
	<
		T, U,
		std::void_t<decltype(T(std::declval<U>()))>
	>
	{
		inline constexpr T operator ()(const U& val)
		{
			return T(val);
		}
	};

	class BitAddress
	{
		public:
			constexpr BitAddress(void* byteAddress, size_t bitOffset);

			constexpr byte* GetByteAddress() const;
			constexpr uint8_t GetBitOffset() const;
		private:
			byte* mByteAddress;
			uint8_t mBitOffset;
	};

	inline constexpr BitAddress::BitAddress(void* byteAddress, size_t bitOffset) :
		mByteAddress((byte*)(byteAddress) + (bitOffset/8)*sizeof(uint8_t)),
		mBitOffset(bitOffset % 8)
	{
	}

	inline constexpr byte* BitAddress::GetByteAddress() const { return mByteAddress; }
	inline constexpr uint8_t BitAddress::GetBitOffset() const { return mBitOffset; }

	class ConstBitAddress
	{
		public:
			constexpr ConstBitAddress(const void* byteAddress, size_t bitOffset);

			constexpr const byte* GetByteAddress() const;
			constexpr uint8_t GetBitOffset() const;
		private:
			const byte* mByteAddress;
			uint8_t mBitOffset;
	};

	inline constexpr ConstBitAddress::ConstBitAddress(const void* byteAddress, size_t bitOffset) :
		mByteAddress((byte*)(byteAddress) + (bitOffset/8)*sizeof(uint8_t)),
		mBitOffset(bitOffset % 8)
	{
	}

	inline constexpr const byte* ConstBitAddress::GetByteAddress() const { return mByteAddress; }
	inline constexpr uint8_t ConstBitAddress::GetBitOffset() const { return mBitOffset; }

	template <typename T>
	bool GetIsAligned(const void* ptr)
	{
		return (uintptr_t(ptr) % alignof(T)) == 0;
	}

	template <typename T, typename U>
	void Set(void* dst, const void* src)
	{
		static_assert(is_trivial_v<T> and is_trivial_v<U>);

		if (!(GetIsAligned<T>(dst) and GetIsAligned<U>(src)))
			throw invalid_argument("Unaligned access unsupported.");

		*reinterpret_cast<T*>(dst) = Cast<T, U>()(*reinterpret_cast<const U*>(src));
	}

	template <typename T>
	void Set(void* dst, const void* src, ScalarFormat srcFormat)
	{
		switch (srcFormat)
		{
			case ScalarFormat::Void:
				if (!is_same_v<T, void>)
					throw logic_error("Void element type.");
				break;
			case ScalarFormat::Float32:
				Set<T, float>(dst, src);
				break;
			case ScalarFormat::Float64:
				Set<T, double>(dst, src);
				break;
			case ScalarFormat::NormalizedUInt8:
				Set<T, normalized_uint8>(dst, src);
				break;
			case ScalarFormat::UInt16:
				Set<T, uint16_t>(dst, src);
				break;
			case ScalarFormat::UInt32:
				Set<T, uint32_t>(dst, src);
				break;
		}
	}

	void SetScalar(void* dst, ScalarFormat dstFormat, const void* src, ScalarFormat srcFormat)
	{
		switch (dstFormat)
		{
			case ScalarFormat::Void:
				if (srcFormat != ScalarFormat::Void)
					throw logic_error("Void element type.");
					break;
			case ScalarFormat::Float32:
				Set<float>(dst, src, srcFormat);
				break;
			case ScalarFormat::Float64:
				Set<double>(dst, src, srcFormat);
				break;
			case ScalarFormat::NormalizedUInt8:
				Set<normalized_uint8>(dst, src, srcFormat);
				break;
			case ScalarFormat::UInt16:
				Set<uint16_t>(dst, src, srcFormat);
				break;
			case ScalarFormat::UInt32:
				Set<uint32_t>(dst, src, srcFormat);
				break;
		}
	}

	void SetScalar(BitAddress dst, ScalarFormatInfo dstFormat, ConstBitAddress src, ScalarFormatInfo srcFormat)
	{
		if (!(dst.GetBitOffset() == 0 and src.GetBitOffset() == 0))
			throw logic_error("Only byte-aligned addresses currently supported.");

		SetScalar(dst.GetByteAddress(), dstFormat, src.GetByteAddress(), srcFormat);
	}

	void SetStruct(void* dst, const StructFormat& dstFormat, const void* src, const StructFormat& srcFormat)
	{
		unordered_map<Attribute, StructFormatField> dstFields;

		for (const auto dstField : dstFormat.GetFields())
			dstFields.emplace(dstField.Attribute, dstField);

		for (const auto srcField : srcFormat.GetFields())
		{
			const auto attr = srcField.Attribute;
			const auto& dstField = dstFields.at(attr);

			if (const auto* srcFieldFormatS = get_if<ScalarFormat>(&srcField.Format))
			{
				if (const auto* dstFieldFormatS = get_if<ScalarFormat>(&dstField.Format))
				{
					SetScalar
					(
						BitAddress { dst, dstField.OffsetInBits },
						*dstFieldFormatS,
						ConstBitAddress { src, srcField.OffsetInBits },
						*srcFieldFormatS
					);
				}
				else
					throw logic_error("Internal Kros Error: Subelement not yet support.");
			}
			else
				throw logic_error("Internal Kros Error: Subelement not yet support.");

			dstFields.erase(attr);
		}

		if (dstFields.size())
			throw invalid_argument("Missing attributes.");
	}

	void Copy(void* dst, const ElementFormat& dstFormat, const void* src, const ElementFormat& srcFormat)
	{
		if (dstFormat == srcFormat)
		{
			if (const auto size = dstFormat.TryGetSizeInBytes())
			{
				// Direct Copy
				copy_n((const byte *)(src), *size, (byte *)(dst));
				return;
			}
		}

		if (const auto dstFormatStruct = get_if<StructFormat>(&dstFormat))
		{
			if (const auto srcFormatStruct = get_if<StructFormat>(&srcFormat))
				SetStruct(dst, *dstFormatStruct, src, *srcFormatStruct);
			else
				throw logic_error("Source and destination must be both structs or both scalars.");
		}
		else if (const auto dstFormatScalar = get_if<ScalarFormat>(&dstFormat))
		{
			if (const auto srcFormatScalar = get_if<ScalarFormat>(&srcFormat))
				SetScalar(dst, *dstFormatScalar, src, *srcFormatScalar);
			else
				throw logic_error("Source and destination must be both structs or both scalars.");
		}
		else
			throw logic_error("Source and destination must be both structs or both scalars.");
	}
}

ConstElementReference ConstElementReference::Get(Attribute attribute) const
{
	const auto& field = *get<StructFormat>(mFormat).TryGetField(attribute);

	return ConstElementReference((const byte*)(mPtr) + field.TryGetOffsetInBytes().value(), field.Format);
}

ElementReference ElementReference::Get(Attribute attribute) const
{
	const auto& field = *get<StructFormat>(mFormat).TryGetField(attribute);

	return ElementReference((byte*)(mPtr) + field.TryGetOffsetInBytes().value(), field.Format);
}

void ConstElementReference::GetIndirect(void* valuePtr, ElementFormat format) const
{
	Copy(valuePtr, format, mPtr, mFormat);
}

void ElementReference::GetIndirect(void* valuePtr, ElementFormat format) const
{
	Copy(valuePtr, format, mPtr, mFormat);
}

void ElementReference::SetIndirect(const void* valuePtr, ElementFormat format) const
{
	Copy(mPtr, mFormat, valuePtr, format);
}
