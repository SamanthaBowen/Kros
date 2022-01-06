#ifndef Kros_XrUi_Scenes_OpenglImageHandle_hpp
#define Kros_XrUi_Scenes_OpenglImageHandle_hpp

#include <GL/glcorearb.h>

#include "ImageHandle.hpp"

namespace Kros::XrUi::Scenes
{
	class OpenglImageHandle :
		public ImageHandle
	{
		public:
			OpenglImageHandle() = default;
			OpenglImageHandle(std::nullptr_t other);
			explicit OpenglImageHandle(ImageHandle other);

			OpenglImageHandle& operator =(std::nullptr_t rhs);

			GLuint GetId() const;
			GLenum GetTarget() const;
	};

	inline OpenglImageHandle::OpenglImageHandle(std::nullptr_t other) :
		OpenglImageHandle()
	{
	}

	inline OpenglImageHandle& OpenglImageHandle::operator =(std::nullptr_t rhs)
	{
		assign(rhs);
		return *this;
	}
}

#endif
