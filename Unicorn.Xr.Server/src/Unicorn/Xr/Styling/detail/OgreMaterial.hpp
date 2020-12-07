#ifndef Unicorn_Xr_Styling_detail_OgreMaterial_hpp
#define Unicorn_Xr_Styling_detail_OgreMaterial_hpp

#include <memory>

#include "../Material.hpp"

namespace Unicorn::Xr::Styling::detail
{
	class OgreMaterial final :
		public Material
	{
		public:
			OgreMaterial(const OgreMaterial &other) = default;
			OgreMaterial(OgreMaterial &&other) = default;
			
			OgreMaterial(std::shared_ptr<Ogre::Material> internal);
			
			virtual ~OgreMaterial();
			
			virtual bool equals(const Material &rhs) const override final;
			//virtual bool not_equals(const Material &rhs) const override final;
			
			virtual Material *clone() const& override final;
			virtual Material *clone() && override final;
			
			virtual size_t hash_code() const override final;

			virtual std::shared_ptr<Ogre::Material> GetOgreMaterial() const override;
		private:
			std::shared_ptr<Ogre::Material> mInternal;
	};
	
	inline bool OgreMaterial::equals(const Material &rhs) const
	{
		if (const auto rhsOgre = dynamic_cast<const OgreMaterial *>(&rhs))
			return mInternal == rhsOgre->mInternal;
		else
			return false;
	}
	
	/*
	inline bool OgreMaterial::not_equals(const Material &rhs) const
	{
		if (const auto rhsOgre = dynamic_cast<const OgreMaterial *>(&rhs))
			return mInternal != rhsOgre->mInternal;
		else
			return true;
	}
	*/
	
	inline Material *OgreMaterial::clone() const&
	{
		return new OgreMaterial(*this);
	}
	
	inline Material *OgreMaterial::clone() &&
	{
		return new OgreMaterial(std::move(*this));
	}
	
	inline size_t OgreMaterial::hash_code() const
	{
		return std::hash<std::shared_ptr<Ogre::Material>>()(mInternal);
	}
}

#endif
