#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassicBounds_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassicBounds_hpp

namespace Kros::XrUi::Scenes::detail
{
	struct OgreClassicBounds
	{
		static const OgreClassicBounds Zero;
		static const OgreClassicBounds Infinity;

		Ogre::AxisAlignedBox Box;
		Ogre::Real Radius;

		void Merge(const OgreClassicBounds& bounds);
	};

	inline const OgreClassicBounds OgreClassicBounds::Zero
	{
		Ogre::AxisAlignedBox::Extent::EXTENT_NULL,
		0
	};

	inline const OgreClassicBounds OgreClassicBounds::Infinity
	{
		Ogre::AxisAlignedBox::Extent::EXTENT_INFINITE,
		std::numeric_limits<Ogre::Real>::infinity()
	};

	inline void OgreClassicBounds::Merge(const OgreClassicBounds& bounds)
	{
		Box.merge(bounds.Box);
		Radius = std::max(Radius, bounds.Radius);
	}
}

#endif
