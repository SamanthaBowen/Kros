#ifndef Kros_XrUi_Scenes_SamplerHandle_hpp
#define Kros_XrUi_Scenes_SamplerHandle_hpp

#include <memory>

#include "Sampler.hpp"

namespace Ogre
{
	class Sampler;
}

namespace Kros::XrUi::Scenes
{
	class SamplerAccess;
	class TextureUnitView;

	class SamplerHandle
	{
		friend SamplerAccess;
		friend TextureUnitView;

		public:
			SamplerHandle();
			SamplerHandle(std::shared_ptr<Ogre::Sampler> ogre);

			SamplerAccess operator *() const;
		private:
			std::shared_ptr<Ogre::Sampler> mOgre;

			std::shared_ptr<Ogre::Sampler> GetOgre() const &;
			std::shared_ptr<Ogre::Sampler> GetOgre() &&;
	};

	class SamplerAccess
	{
		friend SamplerHandle;

		public:
			SamplerAccess& operator =(Sampler value);
		private:
			const SamplerHandle& mHandle;

			SamplerAccess(const SamplerHandle& handle);

			void Set(Sampler value);
	};

	inline SamplerAccess SamplerHandle::operator *() const
	{
		return SamplerAccess(*this);
	}

	inline SamplerAccess::SamplerAccess(const SamplerHandle& handle) :
		mHandle(handle)
	{
	}

	inline SamplerAccess& SamplerAccess::operator =(Sampler value)
	{
		Set(std::move(value));
		return *this;
	}
}

#endif
