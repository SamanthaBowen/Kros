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

#ifndef Kros_XrUi_Scenes_RenderTargetHandle_hpp
#define Kros_XrUi_Scenes_RenderTargetHandle_hpp

#include <memory>

namespace Ogre
{
	class RenderTarget;
}

namespace Kros::XrUi::Scenes
{
	class RenderTargetHandle
	{
		public:
			RenderTargetHandle() = default;
			RenderTargetHandle(std::nullptr_t other);
			RenderTargetHandle(std::shared_ptr<Ogre::RenderTarget> ogre);

			RenderTargetHandle& operator =(std::nullptr_t rhs);

			std::shared_ptr<Ogre::RenderTarget> GetOgre() const;
		private:
			std::shared_ptr<Ogre::RenderTarget> mOgre;

			void assign(std::nullptr_t rhs);
	};

	inline RenderTargetHandle::RenderTargetHandle(std::nullptr_t other) :
		RenderTargetHandle()
	{
	}

	inline RenderTargetHandle& RenderTargetHandle::operator =(std::nullptr_t rhs)
	{
		assign(rhs);
		return *this;
	}

	inline void RenderTargetHandle::assign(std::nullptr_t rhs)
	{
		mOgre = rhs;
	}
}

#endif
