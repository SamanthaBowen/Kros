#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_Bounds_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_Bounds_hpp

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	struct Bounds
	{
		static const Bounds Zero;
		static const Bounds Infinity;

		Ogre::AxisAlignedBox Box;
		Ogre::Real Radius;

		void Merge(const Bounds& bounds);
	};

	inline const Bounds Bounds::Zero
	{
		Ogre::AxisAlignedBox::Extent::EXTENT_NULL,
		0
	};

	inline const Bounds Bounds::Infinity
	{
		Ogre::AxisAlignedBox::Extent::EXTENT_INFINITE,
		std::numeric_limits<Ogre::Real>::infinity()
	};

	inline void Bounds::Merge(const Bounds& bounds)
	{
		Box.merge(bounds.Box);
		Radius = std::max(Radius, bounds.Radius);
	}
}

#endif
