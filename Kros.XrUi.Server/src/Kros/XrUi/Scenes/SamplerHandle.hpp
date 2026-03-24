/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
