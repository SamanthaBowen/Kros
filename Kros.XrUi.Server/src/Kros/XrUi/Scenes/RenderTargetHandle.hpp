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
