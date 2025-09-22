#ifndef Kros_XrUi_Scenes_Sampler_hpp
#define Kros_XrUi_Scenes_Sampler_hpp

#include <cstdint>
#include <boost/qvm/vec.hpp>

namespace Kros::XrUi::Scenes
{
	enum class Filter :
		uint8_t
	{
		Nearest,
		Linear,
		Anisotropic
	};

	enum class MipsFilter :
		uint8_t
	{
		None,
		Nearest,
		Linear,
	};

	enum class TextureEdge :
		uint8_t
	{
		Wrap,
		Mirror,
		Clamp,
	};

	struct Sampler
	{
		Filter MinificationFilter;
		Filter MagnificationFilter;
		MipsFilter MipsFilter;

		boost::qvm::vec<TextureEdge, 3> Edges;

		Sampler();
		Sampler(Filter filter, enum MipsFilter mipsFilter);
	};
}

namespace boost
{
	namespace qvm
	{
		template <>
		struct is_scalar<Kros::XrUi::Scenes::TextureEdge> :
			public std::true_type
		{
		};
	}
}

#endif
