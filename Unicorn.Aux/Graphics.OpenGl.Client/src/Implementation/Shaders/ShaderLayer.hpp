#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ShaderLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ShaderLayer_hpp

#include <memory>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include <glm/glm.hpp>

#include <Unicorn/Utils/array_view.hpp>

#include "ProgramRef.hpp"
#include "ProgramPipelineRef.hpp"
#include "ShaderRef.hpp"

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
	class Context;
	class ShaderRef;

	class ShaderLayer
	{
		friend class detail::Context;
		friend class detail::ShaderRef;

		public:
			constexpr ShaderRef GetShader(GLuint shader)
			{
				// TODO: Check if valid shader?
				return ShaderRef(this, shader);
			}

			constexpr ProgramRef GetProgram(GLuint program)
			{
				return ProgramRef(program);
			}

			constexpr ProgramPipelineRef GetProgramPipeline(GLuint programPipeline)
			{
				return ProgramPipelineRef(programPipeline);
			}

			ShaderRef CreateShader(GLenum shaderType);
			void DeleteShader(ShaderRef shader);

			ProgramRef CreateProgram();
			void DeleteProgram(ProgramRef program);
			ProgramRef GetCurrentProgram();
			void UseProgram(ProgramRef program);

			void CreateProgramPipelines(GLsizei n, GLuint (&out)[]);
			void DeleteProgramPipelines(Utils::array_view<GLuint> programPipelines);
			void BindProgramPipeline(ProgramPipelineRef programPipeline);

			GLuint GetMaxUniformLocations() const;
			GLuint GetMaxSubroutineUniformLocations() const;
		private:
			struct ShaderData
			{
				std::unique_ptr<std::vector<std::basic_string<GLchar>>> Sources;

				constexpr ShaderData()
				{
				}
			};

			Context *const mContext;
			const GLuint ReservedUniformLocationsCount;

			GLuint mCurrentProgramId;
			std::vector<ShaderData> mShaders;

			ShaderLayer(Context *context);

			void UpdateReservedUniforms();
			void SetPostProjectionMatrix(const glm::mat4 &postProjectionMatrix);
			GLuint GetReservedUniformLocation(GLuint internalId);
	};
}
}
}
}
}

#endif
