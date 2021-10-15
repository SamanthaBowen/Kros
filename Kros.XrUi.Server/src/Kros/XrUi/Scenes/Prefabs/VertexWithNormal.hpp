#ifndef Kros_XrUi_Scenes_Prefabs_VertexWithNormal_hpp
#define Kros_XrUi_Scenes_Prefabs_VertexWithNormal_hpp

#include <boost/qvm/vec.hpp>

#include "../Elements/ElementTraits.hpp"

namespace Kros::XrUi::Scenes
{
	namespace Prefabs
	{
		struct VertexWithNormal
		{
			boost::qvm::vec<float, 3> Position;
			boost::qvm::vec<float, 3> Normal;
		};
	}

	template <>
	struct Scenes::StructTraits<Prefabs::VertexWithNormal>
	{
		inline static const std::array<StructFormatField, 2> Fields =
			{
				StructFormatField { Attribute::Position, &Prefabs::VertexWithNormal::Position },
				StructFormatField { Attribute::Normal, &Prefabs::VertexWithNormal::Normal }
			};
	};
}

#endif
