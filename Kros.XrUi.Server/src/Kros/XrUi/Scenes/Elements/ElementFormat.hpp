// HACK: Avoid include problems.
#include "StructFormat.hpp"

#ifndef Kros_XrUi_Scenes_Elements_ElementFormat_hpp
#define Kros_XrUi_Scenes_Elements_ElementFormat_hpp

#include <type_traits>
#include <variant>
#include <Kros/Utils/Math/Functions.hpp>
#include <Kros/Aux/Media/Video/PixelImageEncoding.hpp>

#include "ScalarFormat.hpp"

namespace Kros::XrUi::Scenes
{
	class ElementFormat;

	template <typename T>
	const T* get_if(const ElementFormat* obj);

	template <typename T>
	T* get_if(ElementFormat* obj);

	template <typename T>
	const T& get(const ElementFormat& obj);

	template <typename T>
	T& get(ElementFormat& obj);

	class ElementFormat
	{
		template <typename T>
		friend const T* Scenes::get_if(const ElementFormat* obj);

		template <typename T>
		friend T* Scenes::get_if(ElementFormat* obj);

		template <typename T>
		friend const T& Scenes::get(const ElementFormat& obj);

		template <typename T>
		friend T& Scenes::get(ElementFormat& obj);

		public:
			ElementFormat(ScalarFormat value);
			ElementFormat(ScalarFormatInfo value);
			ElementFormat(const StructFormat &value);
			ElementFormat(StructFormat &&value);

			ElementFormat(Aux::Media::Video::PixelImageEncoding encoding);

			explicit operator Aux::Media::Video::PixelImageEncoding() const;

			bool operator ==(const ElementFormat& rhs) const;
			bool operator !=(const ElementFormat& rhs) const;

			size_t GetSizeInBits() const;
			size_t GetMinimumSizeInBytes() const;
			std::optional<size_t> TryGetSizeInBytes() const;
		private:
			std::variant<ScalarFormat, StructFormat> mValue;
	};

	template <typename T>
	const T* get_if(const ElementFormat* obj)
	{
		return get_if<T>(&obj->mValue);
	}

	template <typename T>
	T* get_if(ElementFormat* obj)
	{
		return get_if<T>(&obj->mValue);
	}

	template <typename T>
	const T& get(const ElementFormat& obj)
	{
		return get<T>(obj.mValue);
	}

	template <typename T>
	T& get(ElementFormat& obj)
	{
		return get<T>(obj.mValue);
	}

	inline ElementFormat::ElementFormat(ScalarFormat value) :
		mValue(value)
	{
	}

	inline ElementFormat::ElementFormat(ScalarFormatInfo value) :
		ElementFormat(ScalarFormat(value))
	{
	}

	inline ElementFormat::ElementFormat(const StructFormat &value) :
		mValue(value)
	{
	}

	inline ElementFormat::ElementFormat(StructFormat &&value) :
		mValue(std::move(value))
	{
	}

	inline ElementFormat::ElementFormat(Aux::Media::Video::PixelImageEncoding encoding) :
		ElementFormat(StructFormat(encoding))
	{
	}

	inline ElementFormat::operator Aux::Media::Video::PixelImageEncoding() const
	{
		return Aux::Media::Video::PixelImageEncoding(std::get<StructFormat>(mValue));
	}

	inline bool ElementFormat::operator ==(const ElementFormat& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool ElementFormat::operator !=(const ElementFormat& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t ElementFormat::GetSizeInBits() const
	{
		return
			std::visit
			(
				[](const auto& v) -> size_t
				{
					if constexpr (std::is_same_v<std::decay_t<decltype(v)>, ScalarFormat>)
						return ScalarFormatInfo(v).GetSizeInBits();
					else
						return v.GetSizeInBits();
				},
				mValue
			);
	}

	inline size_t ElementFormat::GetMinimumSizeInBytes() const
	{
		return Utils::Math::divide_round_away_from_zero(GetSizeInBits(), 8);
	}

	inline std::optional<size_t> ElementFormat::TryGetSizeInBytes() const
	{
		return Utils::Math::try_divide_evenly(GetSizeInBits(), 8);
	}
}

#endif
