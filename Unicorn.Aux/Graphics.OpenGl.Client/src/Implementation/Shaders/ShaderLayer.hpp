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

#include "Program.hpp"
#include "ProgramPipeline.hpp"
#include "Shader.hpp"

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
	class Shader;

	class ShaderLayer
	{
		friend class detail::Context;
		friend class detail::Shader;

		public:
			bool GetIsPointSizeEnabled();
			void SetIsPointSizeEnabled(bool enabled);

			constexpr Shader GetShader(GLuint shader)
			{
				// TODO: Check if valid shader?
				return Shader(this, shader);
			}

			constexpr Program GetProgram(GLuint program)
			{
				return Program(program);
			}

			constexpr ProgramPipeline GetProgramPipeline(GLuint programPipeline)
			{
				return ProgramPipeline(programPipeline);
			}

			Shader CreateShader(GLenum shaderType);
			void DeleteShader(Shader shader);

			Program CreateProgram();
			void DeleteProgram(Program program);
			Program GetCurrentProgram();
			void UseProgram(Program program);

			void CreateProgramPipelines(GLsizei n, GLuint (&out)[]);
			void DeleteProgramPipelines(Utils::array_view<GLuint> programPipelines);
			void BindProgramPipeline(ProgramPipeline programPipeline);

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
