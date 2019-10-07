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
			OgreMaterial(const OgreMaterial &other) = default;
			OgreMaterial(OgreMaterial &&other) = default;
			
			OgreMaterial(std::shared_ptr<Ogre::Material> internal);
			
			virtual ~OgreMaterial();
			
			virtual Material *clone() const& override;
			virtual Material *clone() && override;
		private:
			std::shared_ptr<Ogre::Material> mInternal;
			
			virtual std::shared_ptr<Ogre::Material> GetOgreMaterial() const override;
	};
	
	inline Material *OgreMaterial::clone() const&
	{
		return new OgreMaterial(*this);
	}
	
	inline Material *OgreMaterial::clone() &&
	{
		return new OgreMaterial(std::move(*this));
	}
}

#endif
