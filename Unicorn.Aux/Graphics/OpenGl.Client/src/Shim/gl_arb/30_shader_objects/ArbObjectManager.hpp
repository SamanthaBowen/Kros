#ifndef Unicorn_Aux_Graphics_OpenGl_detail_ArbObjectManager_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_ArbObjectManager_hpp

#include <vector>

#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <GL/glext.h>

#include "Implementation/Shaders/Program.hpp"
#include "Implementation/Shaders/Shader.hpp"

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
	class ArbObjectRef;

	class ArbObjectManager
	{
		friend ArbObjectRef;

		public:
			static ArbObjectManager Instance;

			ArbObjectRef GetObject(GLhandleARB handle);
			Program GetProgram(GLhandleARB handle);
			ArbObjectRef FindObject(Program program);
			ArbObjectRef FindObject(Shader shader);
			ArbObjectRef CreateProgram();
			ArbObjectRef CreateShader(GLenum shaderType);
			void DeleteObject(ArbObjectRef object);
		private:
			struct ArbObjectData
			{
				GLuint VanillaId;
				GLenum Type;

				constexpr ArbObjectData() :
					VanillaId(0),
					Type(0)
				{
				}

				constexpr ArbObjectData(std::nullptr_t np) :
					ArbObjectData()
				{
				}

				ArbObjectData(GLuint vanillaId, GLenum type) :
					VanillaId(vanillaId),
					Type(type)
				{
				}
			};

			std::vector<ArbObjectData> mObjects;
			size_t mNextIndex;

			ArbObjectManager();

			size_t FreeIndex();
	};
}
}
}
}
}

#include <Shim/gl_arb/30_shader_objects/ArbObjectRef.hpp>

#endif
