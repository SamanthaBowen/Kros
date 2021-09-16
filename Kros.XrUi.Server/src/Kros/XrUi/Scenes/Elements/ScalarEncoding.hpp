#ifndef Kros_XrUi_Scenes_Elements_ScalarEncoding_hpp
#define Kros_XrUi_Scenes_Elements_ScalarEncoding_hpp

namespace Kros::XrUi::Scenes
{
	enum class ScalarEncoding
	{
		Float32,
	};

	template <typename T>
	struct ScalarTraits;

	template <>
	struct ScalarTraits<float>
	{
		static inline constexpr const ScalarEncoding Encoding = ScalarEncoding::Float32;
	};
}

#endif
