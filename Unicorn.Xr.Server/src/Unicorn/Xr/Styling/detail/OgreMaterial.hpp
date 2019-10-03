#ifndef Unicorn_Xr_Styling_detail_OgreMaterial_hpp
#define Unicorn_Xr_Styling_detail_OgreMaterial_hpp

#include <memory>

#include "../Material.hpp"

namespace Unicorn::Xr::Styling::detail
{
	class OgreMaterial :
		public Material
	{
		public:
			OgreMaterial(std::shared_ptr<Ogre::Material> internal);
			virtual ~OgreMaterial();
		private:
			std::shared_ptr<Ogre::Material> mInternal;
			
			virtual std::shared_ptr<Ogre::Material> GetOgreMaterial() override;
	};
}

#endif
