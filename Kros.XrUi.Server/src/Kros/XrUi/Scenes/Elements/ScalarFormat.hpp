#ifndef Kros_XrUi_Scenes_Elements_ScalarFormat_hpp
#define Kros_XrUi_Scenes_Elements_ScalarFormat_hpp

namespace Kros::XrUi::Scenes
{
	enum class ScalarFormat
	{
		Float32,
	};

	struct ScalarFormatInfo
	{
		ScalarFormat Value;

		constexpr ScalarFormatInfo(ScalarFormat value);
		constexpr operator ScalarFormat() const;

		constexpr size_t GetSizeInBits() const;
	};

	template <typename T>
	struct ScalarTraits;

	template <>
	struct ScalarTraits<float>
	{
		static inline constexpr const ScalarFormat Format = ScalarFormat::Float32;
	};

	constexpr ScalarFormatInfo::ScalarFormatInfo(ScalarFormat value) :
		Value(value)
	{
	}

	constexpr ScalarFormatInfo::operator ScalarFormat() const
	{
		return Value;
	}

	constexpr size_t ScalarFormatInfo::GetSizeInBits() const
	{
		switch (Value)
		{
			case ScalarFormat::Float32:
				return sizeof(float);
		}
	}
}

#endif
