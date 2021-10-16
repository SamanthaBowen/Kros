#ifndef Kros_XrUi_Scenes_Meshes_Topologies_VertexIndex_hpp
#define Kros_XrUi_Scenes_Meshes_Topologies_VertexIndex_hpp

#include <array>

#include "../../Elements/StructFormat.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	struct VertexIndex
	{
		T Value;
	};

	using VertexIndex16 = VertexIndex<uint16_t>;
	using VertexIndex32 = VertexIndex<uint32_t>;

	template <typename T>
	struct StructTraits<VertexIndex<T>>
	{
		inline static const std::array<StructFormatField, 1> Fields =
			{
				StructFormatField { Attribute::VertexIndex, &VertexIndex<T>::Value }
			};
	};
}

#endif
