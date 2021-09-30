#include "ElementReference.hpp"

#include <Kros/Utils/normalized_int.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi::Scenes;

namespace
{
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

		*reinterpret_cast<T*>(dst) = T(*reinterpret_cast<const U*>(src));
	}

	void Set(void* dst, ScalarFormat dstFormat, const void* src, ScalarFormat srcFormat)
	{
		switch (dstFormat)
		{
			case ScalarFormat::Float32:
				switch (srcFormat)
				{
					case ScalarFormat::Float32:
						Set<float, float>(dst, src);
						break;
					case ScalarFormat::NormalizedUInt8:
						Set<float, normalized_uint8>(dst, src);
						break;
				}
				break;
			case ScalarFormat::NormalizedUInt8:
				switch (srcFormat)
				{
					case ScalarFormat::Float32:
						Set<normalized_uint8, float>(dst, src);
						break;
					case ScalarFormat::NormalizedUInt8:
						Set<normalized_uint8, normalized_uint8>(dst, src);
						break;
				}
				break;
		}
	}

	void SetX(BitAddress dst, ScalarFormatInfo dstFormat, ConstBitAddress src, ScalarFormatInfo srcFormat)
	{
		if (!(dst.GetBitOffset() == 0 and src.GetBitOffset() == 0))
			throw logic_error("Only byte-aligned addresses currently supported.");

		Set(dst.GetByteAddress(), dstFormat, src.GetByteAddress(), srcFormat);
	}
}

void ElementReference::SetIndirect(const void* valuePtr, ElementFormat format) const
{
	unordered_map<Attribute, ElementFormatField> dstFields;

	for (const auto dstField : mFormat.GetFields())
		dstFields.emplace(dstField.Attribute, dstField);

	for (const auto srcField : format.GetFields())
	{
		const auto attr = srcField.Attribute;
		const auto& dstField = dstFields.at(attr);

		if (const auto* srcFieldFormatS = get_if<ScalarFormatInfo>(&srcField.Format))
		{
			if (const auto* dstFieldFormatS = get_if<ScalarFormatInfo>(&dstField.Format))
			{
				SetX
				(
					BitAddress { mPtr, dstField.OffsetInBits },
					*dstFieldFormatS,
					ConstBitAddress { valuePtr, srcField.OffsetInBits },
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
