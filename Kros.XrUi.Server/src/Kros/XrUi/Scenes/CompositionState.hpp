#ifndef Kros_XrUi_Scenes_CompositionState_hpp
#define Kros_XrUi_Scenes_CompositionState_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "BlendState.hpp"
#include "DepthState.hpp"

namespace Ogre
{
	class Pass;
}

namespace Kros::XrUi::Scenes
{
	struct CompositionState
	{
		public:
			static const CompositionState Opaque;
			static const CompositionState Transparent;

			DepthState Depth;
			BlendState Blend;

			constexpr CompositionState(DepthState depth, BlendState blend);

			constexpr bool operator ==(CompositionState rhs) const;
			constexpr size_t hash_code() const;

			void WriteToOgre(Ogre::Pass* pass) const;
	};

	inline constexpr CompositionState::CompositionState(DepthState depth, BlendState blend) :
		Depth(depth),
		Blend(blend)
	{
	}

	inline constexpr bool CompositionState::operator ==(CompositionState rhs) const
	{
		return
			(Depth == rhs.Depth) and
			(Blend == rhs.Blend);
	}

	inline constexpr size_t CompositionState::hash_code() const
	{
		return Utils::combined_hash(Depth, Blend);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::CompositionState>
	{
		inline constexpr size_t operator ()(const Kros::XrUi::Scenes::CompositionState &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
