#ifndef Unicorn_Aux_Graphics_OpenGl_detail_OriginalGet_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_OriginalGet_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
	void OriginalGet(GLenum pname, GLboolean *params);
	void OriginalGet(GLenum pname, GLdouble *params);
	void OriginalGet(GLenum pname, GLfloat *params);
	void OriginalGet(GLenum pname, GLint *params);
	void OriginalGet(GLenum pname, GLuint *params);
	void OriginalGet(GLenum pname, GLint64 *params);
	void OriginalGet(GLenum pname, GLvoid **params);
	void OriginalGet(GLenum pname, const GLubyte **params);
	void OriginalGet(GLenum pname, GLuint index, GLboolean *params);
	void OriginalGet(GLenum pname, GLuint index, GLdouble *params);
	void OriginalGet(GLenum pname, GLuint index, GLfloat *params);
	void OriginalGet(GLenum pname, GLuint index, GLint *params);
	void OriginalGet(GLenum pname, GLuint index, GLint64 *params);
	void OriginalGet(GLenum pname, GLuint index, const GLubyte **params);

	template <typename T>
	void OriginalGet(GLenum pname, T (*params)[])
	{
		OriginalGet(pname, reinterpret_cast<T*>(params));
	}

	template <typename T, size_t L>
	void OriginalGet(GLenum pname, T (*params)[L])
	{
		OriginalGet(pname, reinterpret_cast<T*>(params));
	}

	template <typename T>
	void OriginalGet(GLenum pname, GLuint index, T (*params)[])
	{
		OriginalGet(pname, index, reinterpret_cast<T*>(params));
	}

	template <typename T, size_t L>
	void OriginalGet(GLenum pname, GLuint index, T (*params)[L])
	{
		OriginalGet(pname, index, reinterpret_cast<T*>(params));
	}
}
}
}
}
}

#endif
