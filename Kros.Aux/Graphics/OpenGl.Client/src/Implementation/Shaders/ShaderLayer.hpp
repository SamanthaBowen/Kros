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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_ShaderLayer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_ShaderLayer_hpp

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

#include <Kros/Utils/array_view.hpp>

#include "Program.hpp"
#include "ProgramPipeline.hpp"
#include "Shader.hpp"
#include "ShaderStage.hpp"
#include "Stages/VertexShaderStage.hpp"
#include "Stages/TessControlShaderStage.hpp"
#include "Stages/TessEvaluationShaderStage.hpp"
#include "Stages/GeometryShaderStage.hpp"
#include "Stages/FragmentShaderStage.hpp"
#include "Stages/ComputeShaderStage.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;
	class Shader;

	class ShaderLayer
	{
		friend class OpenGl::Context;
		friend class OpenGl::Shader;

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
			GLuint GetMaxVaryingVectors() const;
			GLint GetMinTexelOffset() const;
			GLint GetMaxTexelOffset() const;

			constexpr VertexShaderStage *GetVertexStage();
			constexpr TessControlShaderStage *GetTessControlStage();
			constexpr TessEvaluationShaderStage *GetTessEvaluationStage();
			constexpr GeometryShaderStage *GetGeometryStage();
			constexpr FragmentShaderStage *GetFragmentStage();
			constexpr ComputeShaderStage *GetComputeStage();

			constexpr ShaderStage *GetStageByParameterName(GLenum name);

			GLint GetMaxCombinedAtomicCounters() const;
			GLint GetMaxCombinedAtomicCounterBuffers() const;
			GLint GetMaxCombinedTextureImageUnits() const;
			GLint GetMaxCombinedImageUniforms() const;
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

			VertexShaderStage mStageVertex;
			TessControlShaderStage mStageTessControl;
			TessEvaluationShaderStage mStageTessEvaluation;
			GeometryShaderStage mStageGeometry;
			FragmentShaderStage mStageFragment;
			ComputeShaderStage mStageCompute;

			GLuint mCurrentProgramId;
			std::vector<ShaderData> mShaders;

			ShaderLayer(Context *context);

			void UpdateReservedUniforms();
			void SetPostProjectionMatrix(const glm::mat4 &postProjectionMatrix);
			GLuint GetReservedUniformLocation(GLuint internalId);
	};

	constexpr VertexShaderStage *ShaderLayer::GetVertexStage()
	{
		return &mStageVertex;
	}

	constexpr TessControlShaderStage *ShaderLayer::GetTessControlStage()
	{
		return &mStageTessControl;
	}

	constexpr TessEvaluationShaderStage *ShaderLayer::GetTessEvaluationStage()
	{
		return &mStageTessEvaluation;
	}

	constexpr GeometryShaderStage *ShaderLayer::GetGeometryStage()
	{
		return &mStageGeometry;
	}

	constexpr FragmentShaderStage *ShaderLayer::GetFragmentStage()
	{
		return &mStageFragment;
	}

	constexpr ComputeShaderStage *ShaderLayer::GetComputeStage()
	{
		return &mStageCompute;
	}

	constexpr ShaderStage *ShaderLayer::GetStageByParameterName(GLenum name)
	{
		switch (name)
		{
			case GL_MAX_VERTEX_UNIFORM_COMPONENTS:
			case GL_MAX_VERTEX_ATOMIC_COUNTERS:
			case GL_MAX_VERTEX_ATOMIC_COUNTER_BUFFERS:
			case GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS:
			case GL_MAX_VERTEX_IMAGE_UNIFORMS:
				return &mStageVertex;
			case GL_MAX_TESS_CONTROL_UNIFORM_COMPONENTS:
			case GL_MAX_TESS_CONTROL_ATOMIC_COUNTERS:
			case GL_MAX_TESS_CONTROL_ATOMIC_COUNTER_BUFFERS:
			case GL_MAX_TESS_CONTROL_TEXTURE_IMAGE_UNITS:
			case GL_MAX_TESS_CONTROL_IMAGE_UNIFORMS:
				return &mStageTessControl;
			case GL_MAX_TESS_EVALUATION_UNIFORM_COMPONENTS:
			case GL_MAX_TESS_EVALUATION_ATOMIC_COUNTERS:
			case GL_MAX_TESS_EVALUATION_ATOMIC_COUNTER_BUFFERS:
			case GL_MAX_TESS_EVALUATION_TEXTURE_IMAGE_UNITS:
			case GL_MAX_TESS_EVALUATION_IMAGE_UNIFORMS:
				return &mStageTessEvaluation;
			case GL_MAX_GEOMETRY_UNIFORM_COMPONENTS:
			case GL_MAX_GEOMETRY_ATOMIC_COUNTERS:
			case GL_MAX_GEOMETRY_ATOMIC_COUNTER_BUFFERS:
			case GL_MAX_GEOMETRY_TEXTURE_IMAGE_UNITS:
			case GL_MAX_GEOMETRY_IMAGE_UNIFORMS:
				return &mStageGeometry;
			case GL_MAX_FRAGMENT_UNIFORM_COMPONENTS:
			case GL_MAX_FRAGMENT_ATOMIC_COUNTERS:
			case GL_MAX_FRAGMENT_ATOMIC_COUNTER_BUFFERS:
			case GL_MAX_TEXTURE_IMAGE_UNITS:
			case GL_MAX_FRAGMENT_IMAGE_UNIFORMS:
				return &mStageFragment;
			case GL_MAX_COMPUTE_UNIFORM_COMPONENTS:
			case GL_MAX_COMPUTE_ATOMIC_COUNTERS:
			case GL_MAX_COMPUTE_ATOMIC_COUNTER_BUFFERS:
			case GL_MAX_COMPUTE_TEXTURE_IMAGE_UNITS:
			case GL_MAX_COMPUTE_IMAGE_UNIFORMS:
				return &mStageCompute;
			default:
				return nullptr;
		}
	}
}
}
}
}

#endif
