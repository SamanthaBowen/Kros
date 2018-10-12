#ifndef Unicorn_Sdk_Simulator_detail_ArOverlay_hpp
#define Unicorn_Sdk_Simulator_detail_ArOverlay_hpp

#include <string>

#include <OgreSimpleRenderable.h>
#include <OgreRenderOperation.h>

namespace Unicorn::Sdk::Simulator::detail
{
	class ArOverlay :
		public Ogre::SimpleRenderable
	{
		public:
			ArOverlay();

			void SetMaterial(const Ogre::MaterialPtr &material);
		protected:
			virtual Ogre::Real getSquaredViewDepth(const Ogre::Camera *cam) const override;
			virtual Ogre::Real getBoundingRadius() const override;
	};
}

#endif
