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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_Context_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_Context_hpp

#include <iostream>
#include <stack>
#include <unordered_set>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/glext.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/glext.h>
#include <GL/gl.h>
#endif

#include <glm/glm.hpp>

#include "Version.hpp"

#include "Convert.hpp"
#include "OriginalGet.hpp"

#include "IdentifiedObject.hpp"
#include "PointerObject.hpp"

#include "BufferObjects/BufferObjectLayer.hpp"
#include "Extensions/ExtensionLayer.hpp"
#include "Framebuffers/FramebufferLayer.hpp"
#include "Queries/QueryLayer.hpp"
#include "Renderbuffers/RenderbufferLayer.hpp"
#include "Shaders/ShaderLayer.hpp"
#include "Sync/SyncLayer.hpp"
#include "Textures/TextureLayer.hpp"
#include "TransformFeedbacks/TransformFeedbackLayer.hpp"
#include "VertexArrays/VertexArrayLayer.hpp"
#include "Viewports/ViewportLayer.hpp"
#include "CompatibilityLayer.hpp"
#include "DebugLayer.hpp"
#include "PostFragmentLayer.hpp"
#include "RasterizationLayer.hpp"

#include "ScreenBox.hpp"

// TODO: Move everything out of detail namespace.

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context
	{
		friend class FramebufferLayer;
		friend class FramebufferTarget;
		friend class PostFragmentLayer;

		public:
			enum class Flags :
				int
			{
				ForwardCompatible = GL_CONTEXT_FLAG_FORWARD_COMPATIBLE_BIT,
				Debug = GL_CONTEXT_FLAG_DEBUG_BIT,
				RobustAccess = GL_CONTEXT_FLAG_ROBUST_ACCESS_BIT,
				NoError = GL_CONTEXT_FLAG_NO_ERROR_BIT_KHR
			};

			enum class ProfileMask :
				int
			{
				CoreProfile = GL_CONTEXT_CORE_PROFILE_BIT,
				CompatibilityProfile = GL_CONTEXT_COMPATIBILITY_PROFILE_BIT
			};
		private:
			Version mVersion;

			BufferObjectLayer mBufferObjectLayer;
			DebugLayer mDebugLayer;
			ExtensionLayer mExtensionLayer;
			FramebufferLayer mFramebufferLayer;
			PostFragmentLayer mPostFragmentLayer;
			QueryLayer mQueryLayer;
			RenderbufferLayer mRenderbufferLayer;
			RasterizationLayer mRasterizationLayer;
			ShaderLayer mShaderLayer;
			SyncLayer mSyncLayer;
			TextureLayer mTextureLayer;
			TransformFeedbackLayer mTransformFeedbackLayer;
			VertexArrayLayer mVertexArrayLayer;
			ViewportLayer mViewportLayer;
			CompatibilityLayer mCompatibilityLayer;

			std::stack<GLenum> mErrorStack;
		public:
			static bool HasCurrent();
			static Context *GetCurrent();
			static void SetCurrent(Context *context);

			Context();

			const Version &GetVersion();
			Flags GetFlags();
			ProfileMask GetProfileMask();

			inline BufferObjectLayer *GetBufferObjectLayer()
			{
				return &mBufferObjectLayer;
			}

			inline DebugLayer *GetDebugLayer()
			{
				return &mDebugLayer;
			}

			inline ExtensionLayer *GetExtensionLayer()
			{
				return &mExtensionLayer;
			}

			inline FramebufferLayer *GetFramebufferLayer()
			{
				return &mFramebufferLayer;
			}

			inline QueryLayer *GetQueryLayer()
			{
				return &mQueryLayer;
			}

			inline RenderbufferLayer *GetRenderbufferLayer()
			{
				return &mRenderbufferLayer;
			}

			inline RasterizationLayer *GetRasterizationLayer()
			{
				return &mRasterizationLayer;
			}

			inline ShaderLayer *GetShaderLayer()
			{
				return &mShaderLayer;
			}

			inline SyncLayer *GetSyncLayer()
			{
				return &mSyncLayer;
			}

			inline TextureLayer *GetTextureLayer()
			{
				return &mTextureLayer;
			}

			inline TransformFeedbackLayer *GetTransformFeedbackLayer()
			{
				return &mTransformFeedbackLayer;
			}

			inline VertexArrayLayer *GetVertexArrayLayer()
			{
				return &mVertexArrayLayer;
			}

			inline PostFragmentLayer *GetPostFragmentLayer()
			{
				return &mPostFragmentLayer;
			}

			inline ViewportLayer *GetViewportLayer()
			{
				return &mViewportLayer;
			}

			inline CompatibilityLayer *GetCompatibilityLayer()
			{
				return &mCompatibilityLayer;
			}

			constexpr IdentifiedObject GetObject(GLenum namespace_, GLuint id)
			{
				return IdentifiedObject(namespace_, id);
			}

			constexpr PointerObject<const void *> GetObject(const void *ptr)
			{
				return PointerObject<const void *>(ptr);
			}

			GLsizei GetMaxSamples();

			bool GetIsPrimitiveRestartEnabled();
			void SetIsPrimitiveRestartEnabled(bool enabled);

			// TODO: GetPrimitiveRestartIndex
			void SetPrimitiveRestartIndex(GLuint index);

			// TODO: GetProvokingVertexMode
			void SetProvokingVertexMode(GLenum mode);

			void DrawArrays(GLenum mode, GLint first, GLuint count);
			void DrawArrayInstances(GLenum mode, GLuint first, GLuint count, GLuint baseInstance, GLsizei instanceCount);
			void DrawElements(GLenum mode, GLsizei count, GLenum type, ptrdiff_t indicies);
			void DrawElements(GLenum mode, GLsizei count, GLenum type, ptrdiff_t indicies, GLint baseVertex);
			// TODO: void DrawElementsIndirect(GLenum mode, GLtype, const void *indirect);
			// TODO: DrawElementInstances...
			void DrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, ptrdiff_t indicies);
			void DrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, ptrdiff_t indicies, GLint baseVertex);
			// TODO: DrawMultipleArrays...
			// TODO: DrawMultipleElements...
			// TODO: DrawTransformFeedback...

			template <typename T>
			void Get(GLenum pname, T &params);

			template <typename T>
			void Get(GLenum pname, GLuint index, T &params);

			bool GetIsEnabled(GLenum capability);
			bool GetIsEnabled(GLenum capability, GLuint index);
			void SetIsEnabled(GLenum capability, bool isEnabled);
			void SetIsEnabled(GLenum capability, GLuint index, bool isEnabled);

			void PushError(GLenum error);
			GLenum PeekError();
			GLenum PopError();

			GLenum PopGraphicsResetStatus();
		private:
			template <typename T>
			void Draw(T &&drawCommand);
	};

	/* TODO: Get
		// Core
			// Tess Weirdness
			GL_PATCH_VERTICES
			GL_MAX_TESS_GEN_LEVEL

			// Buffer Object Layer (Deprecated?)
			GL_MAX_TRANSFORM_FEEDBACK_INTERLEAVED_COMPONENTS

		// Compatibility
			GL_MAX_LIGHTS
			GL_MAX_CLIP_PLANES
			GL_MAX_TEXTURE_COORDS
			GL_MAX_TEXTURE_UNITS

		// Uncategorized Weirdness

		// (Deprecated?)
		GL_MAX_CULL_DISTANCES
		GL_MAX_COMBINED_CLIP_AND_CULL_DISTANCES

		GL_MAX_IMAGE_UNITS

		// Shader Layer (Deprecated in GL4)
		GL_MAX_VARYING_FLOATS

		GL_MAX_COMBINED_IMAGE_UNITS_AND_FRAGMENT_OUTPUTS
		GL_MAX_IMAGE_SAMPLES
	*/

	template <typename T>
	void Context::Get(GLenum pname, T &params)
	{
		switch (pname)
		{
			// Context
			case GL_VERSION:
				detail::Convert(GetVersion().Name, params);
				break;
			case GL_MAJOR_VERSION:
				detail::Convert(GetVersion().Major, params);
				break;
			case GL_MINOR_VERSION:
				detail::Convert(GetVersion().Minor, params);
				break;
			case GL_CONTEXT_FLAGS:
				detail::Convert(GetFlags(), params);
				break;
			case GL_CONTEXT_PROFILE_MASK:
				detail::Convert(GetProfileMask(), params);
				break;
			case GL_MAX_SAMPLES:
				detail::Convert(GetMaxSamples(), params);
				break;

			// Buffer Objects
			case GL_ARRAY_BUFFER_BINDING:
			case GL_ATOMIC_COUNTER_BUFFER_BINDING:
			case GL_COPY_READ_BUFFER_BINDING:
			case GL_COPY_WRITE_BUFFER_BINDING:
			case GL_DRAW_INDIRECT_BUFFER_BINDING:
			case GL_DISPATCH_INDIRECT_BUFFER_BINDING:
			case GL_ELEMENT_ARRAY_BUFFER_BINDING:
			case GL_PIXEL_PACK_BUFFER_BINDING:
			case GL_PIXEL_UNPACK_BUFFER_BINDING:
			case GL_QUERY_BUFFER_BINDING:
			case GL_SHADER_STORAGE_BUFFER_BINDING:
			case GL_TEXTURE_BUFFER_BINDING:
			case GL_TRANSFORM_FEEDBACK_BUFFER_BINDING:
			case GL_UNIFORM_BUFFER_BINDING:
				detail::Convert(mBufferObjectLayer.GetBufferObjectTargetByParameter(pname).GetCurrent().Id, params);
				break;
			case GL_MAX_ATOMIC_COUNTER_BUFFER_SIZE:
				detail::Convert(mBufferObjectLayer.GetMaxAtomicCounterBufferSize(), params);
				break;
			case GL_MAX_TEXTURE_BUFFER_SIZE:
				detail::Convert(mBufferObjectLayer.GetMaxTextureBufferTexelCount(), params);
				break;
			//case GL_ARRAY_BUFFER_SIZE:
			case GL_ATOMIC_COUNTER_BUFFER_SIZE:
			//case GL_COPY_READ_BUFFER_SIZE:
			//case GL_COPY_WRITE_BUFFER_SIZE:
			//case GL_DRAW_INDIRECT_BUFFER_SIZE:
			//case GL_DISPATCH_INDIRECT_BUFFER_SIZE:
			//case GL_ELEMENT_ARRAY_BUFFER_SIZE:
			//case GL_PIXEL_PACK_BUFFER_SIZE:
			//case GL_PIXEL_UNPACK_BUFFER_SIZE:
			//case GL_QUERY_BUFFER_SIZE:
			case GL_SHADER_STORAGE_BUFFER_SIZE:
			case GL_TEXTURE_BUFFER_SIZE:
			case GL_TRANSFORM_FEEDBACK_BUFFER_SIZE:
			case GL_UNIFORM_BUFFER_SIZE:
				detail::Convert(mBufferObjectLayer.GetBufferObjectTargetByParameter(pname).GetRangeSize(), params);
				break;
			//case GL_MAX_ARRAY_BUFFER_BINDINGS:
			case GL_MAX_ATOMIC_COUNTER_BUFFER_BINDINGS:
			//case GL_MAX_COPY_READ_BUFFER_BINDINGS:
			//case GL_MAX_COPY_WRITE_BUFFER_BINDINGS:
			//case GL_MAX_DRAW_INDIRECT_BUFFER_BINDINGS:
			//case GL_MAX_DISPATCH_INDIRECT_BUFFER_BINDINGS:
			//case GL_MAX_ELEMENT_ARRAY_BUFFER_BINDINGS:
			//case GL_MAX_PIXEL_PACK_BUFFER_BINDINGS:
			//case GL_MAX_PIXEL_UNPACK_BUFFER_BINDINGS:
			//case GL_MAX_QUERY_BUFFER_BINDINGS:
			case GL_MAX_SHADER_STORAGE_BUFFER_BINDINGS:
			//case GL_MAX_TEXTURE_BUFFER_BINDINGS:
			case GL_MAX_TRANSFORM_FEEDBACK_BUFFERS:
			case GL_MAX_UNIFORM_BUFFER_BINDINGS:
				detail::Convert(mBufferObjectLayer.GetBufferObjectTargetByParameter(pname).GetMaxBindings(), params);
				break;

			// Extensions
			case GL_EXTENSIONS:
				detail::Convert(GetExtensionLayer()->GetActiveExtensionsString(), params);
				break;
			case GL_NUM_EXTENSIONS:
				detail::Convert(GetExtensionLayer()->GetActiveExtensions().size(), params);
				break;

			// Framebuffers
			case GL_DRAW_FRAMEBUFFER_BINDING:
				detail::Convert(mFramebufferLayer.GetDrawFramebufferTarget().GetCurrent().Id, params);
				break;
			case GL_READ_FRAMEBUFFER_BINDING:
				detail::Convert(mFramebufferLayer.GetReadFramebufferTarget().GetCurrent().Id, params);
				break;
			case GL_MAX_DRAW_BUFFERS:
				detail::Convert(mFramebufferLayer.GetDrawFramebufferTarget().GetMaxBufferCount(), params);
				break;

			// Rasterization
			case GL_POINT_SIZE:
				detail::Convert(mRasterizationLayer.GetPointSize(), params);
				break;

			// Shaders
			case GL_CURRENT_PROGRAM:
				detail::Convert(mShaderLayer.GetCurrentProgram().Id, params);
				break;
			case GL_MAX_SUBROUTINE_UNIFORM_LOCATIONS:
				detail::Convert(mShaderLayer.GetMaxSubroutineUniformLocations(), params);
				break;
			case GL_MAX_UNIFORM_LOCATIONS:
				detail::Convert(mShaderLayer.GetMaxUniformLocations(), params);
				break;
			case GL_MAX_VARYING_VECTORS:
				detail::Convert(mShaderLayer.GetMaxVaryingVectors(), params);
				break;
			case GL_MIN_PROGRAM_TEXEL_OFFSET:
				detail::Convert(mShaderLayer.GetMinTexelOffset(), params);
				break;
			case GL_MAX_PROGRAM_TEXEL_OFFSET:
				detail::Convert(mShaderLayer.GetMaxTexelOffset(), params);
				break;

			// Shaders General Limits
			case GL_MAX_COMBINED_ATOMIC_COUNTERS:
				detail::Convert(mShaderLayer.GetMaxCombinedAtomicCounters(), params);
				break;
			case GL_MAX_COMBINED_ATOMIC_COUNTER_BUFFERS:
				detail::Convert(mShaderLayer.GetMaxCombinedAtomicCounterBuffers(), params);
				break;
			case GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS:
				detail::Convert(mShaderLayer.GetMaxCombinedTextureImageUnits(), params);
				break;
			case GL_MAX_COMBINED_IMAGE_UNIFORMS:
				detail::Convert(mShaderLayer.GetMaxCombinedTextureImageUnits(), params);
				break;
			case GL_MAX_VERTEX_UNIFORM_COMPONENTS:
			case GL_MAX_TESS_CONTROL_UNIFORM_COMPONENTS:
			case GL_MAX_TESS_EVALUATION_UNIFORM_COMPONENTS:
			case GL_MAX_GEOMETRY_UNIFORM_COMPONENTS:
			case GL_MAX_FRAGMENT_UNIFORM_COMPONENTS:
			case GL_MAX_COMPUTE_UNIFORM_COMPONENTS:
				detail::Convert(mShaderLayer.GetStageByParameterName(pname)->GetMaxUniformComponents(), params);
				break;
			case GL_MAX_VERTEX_ATOMIC_COUNTERS:
			case GL_MAX_TESS_CONTROL_ATOMIC_COUNTERS:
			case GL_MAX_TESS_EVALUATION_ATOMIC_COUNTERS:
			case GL_MAX_GEOMETRY_ATOMIC_COUNTERS:
			case GL_MAX_FRAGMENT_ATOMIC_COUNTERS:
			case GL_MAX_COMPUTE_ATOMIC_COUNTERS:
				detail::Convert(mShaderLayer.GetStageByParameterName(pname)->GetMaxAtomicCounters(), params);
				break;
			case GL_MAX_VERTEX_ATOMIC_COUNTER_BUFFERS:
			case GL_MAX_TESS_CONTROL_ATOMIC_COUNTER_BUFFERS:
			case GL_MAX_TESS_EVALUATION_ATOMIC_COUNTER_BUFFERS:
			case GL_MAX_GEOMETRY_ATOMIC_COUNTER_BUFFERS:
			case GL_MAX_FRAGMENT_ATOMIC_COUNTER_BUFFERS:
			case GL_MAX_COMPUTE_ATOMIC_COUNTER_BUFFERS:
				detail::Convert(mShaderLayer.GetStageByParameterName(pname)->GetMaxAtomicCounterBuffers(), params);
				break;
			case GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS:
			case GL_MAX_TESS_CONTROL_TEXTURE_IMAGE_UNITS:
			case GL_MAX_TESS_EVALUATION_TEXTURE_IMAGE_UNITS:
			case GL_MAX_GEOMETRY_TEXTURE_IMAGE_UNITS:
			case GL_MAX_TEXTURE_IMAGE_UNITS:
			case GL_MAX_COMPUTE_TEXTURE_IMAGE_UNITS:
				detail::Convert(mShaderLayer.GetStageByParameterName(pname)->GetMaxTextureImageUnits(), params);
				break;
			case GL_MAX_VERTEX_IMAGE_UNIFORMS:
			case GL_MAX_TESS_CONTROL_IMAGE_UNIFORMS:
			case GL_MAX_TESS_EVALUATION_IMAGE_UNIFORMS:
			case GL_MAX_GEOMETRY_IMAGE_UNIFORMS:
			case GL_MAX_FRAGMENT_IMAGE_UNIFORMS:
			case GL_MAX_COMPUTE_IMAGE_UNIFORMS:
				detail::Convert(mShaderLayer.GetStageByParameterName(pname)->GetMaxAtomicCounterBuffers(), params);
				break;

			// Shader Specific Limits
			case GL_MAX_VERTEX_ATTRIBS:
				detail::Convert(mShaderLayer.GetVertexStage()->GetMaxVertexAttributes(), params);
				break;
			case GL_MAX_VERTEX_UNIFORM_VECTORS:
				detail::Convert(mShaderLayer.GetVertexStage()->GetMaxUniformVectors(), params);
				break;
			case GL_MAX_VERTEX_VARYING_COMPONENTS_ARB:
				detail::Convert(mShaderLayer.GetVertexStage()->GetMaxVaryingComponents(), params);
				break;
			case GL_MAX_VERTEX_OUTPUT_COMPONENTS:
				detail::Convert(mShaderLayer.GetVertexStage()->GetMaxOutputComponents(), params);
				break;
			case GL_MAX_TESS_CONTROL_INPUT_COMPONENTS:
				detail::Convert(mShaderLayer.GetTessControlStage()->GetMaxInputComponents(), params);
				break;
			case GL_MAX_TESS_PATCH_COMPONENTS:
				detail::Convert(mShaderLayer.GetTessControlStage()->GetMaxTessPatchComponents(), params);
				break;
			case GL_MAX_TESS_CONTROL_OUTPUT_COMPONENTS:
				detail::Convert(mShaderLayer.GetTessControlStage()->GetMaxOutputComponents(), params);
				break;
			case GL_MAX_TESS_CONTROL_TOTAL_OUTPUT_COMPONENTS:
				detail::Convert(mShaderLayer.GetTessControlStage()->GetMaxTotalOutputComponents(), params);
				break;
			case GL_MAX_TESS_EVALUATION_INPUT_COMPONENTS:
				detail::Convert(mShaderLayer.GetTessEvaluationStage()->GetMaxInputComponents(), params);
				break;
			case GL_MAX_TESS_EVALUATION_OUTPUT_COMPONENTS:
				detail::Convert(mShaderLayer.GetTessEvaluationStage()->GetMaxOutputComponents(), params);
				break;
			case GL_MAX_GEOMETRY_INPUT_COMPONENTS:
				detail::Convert(mShaderLayer.GetGeometryStage()->GetMaxInputComponents(), params);
				break;
			case GL_MAX_GEOMETRY_VARYING_COMPONENTS_ARB:
				detail::Convert(mShaderLayer.GetGeometryStage()->GetMaxVaryingComponents(), params);
				break;
			case GL_MAX_GEOMETRY_OUTPUT_VERTICES:
				detail::Convert(mShaderLayer.GetGeometryStage()->GetMaxOutputVertices(), params);
				break;
			case GL_MAX_GEOMETRY_OUTPUT_COMPONENTS:
				detail::Convert(mShaderLayer.GetGeometryStage()->GetMaxOutputComponents(), params);
				break;
			case GL_MAX_GEOMETRY_TOTAL_OUTPUT_COMPONENTS:
				detail::Convert(mShaderLayer.GetGeometryStage()->GetMaxTotalOutputComponents(), params);
				break;
			case GL_MAX_FRAGMENT_INPUT_COMPONENTS:
				detail::Convert(mShaderLayer.GetFragmentStage()->GetMaxInputComponents(), params);
				break;
			case GL_MAX_FRAGMENT_UNIFORM_VECTORS:
				detail::Convert(mShaderLayer.GetFragmentStage()->GetMaxUniformVectors(), params);
				break;

			// Post Fragment
			case GL_DEPTH_FUNC:
				detail::Convert(mPostFragmentLayer.GetDepthFunction(), params);
				break;

			// Viewports
			case GL_MAX_VIEWPORTS:
				detail::Convert(mViewportLayer.GetMaxViewports(), params);
				break;

			// Compatability
			case GL_MATRIX_MODE:
				detail::Convert(mCompatibilityLayer.GetCurrentMatrixMode(), params);
				break;
			case GL_COLOR_MATRIX:
				detail::ConvertColorOrNormal(mCompatibilityLayer.GetColorMatrix(), params);
				break;
			case GL_MODELVIEW_MATRIX:
				detail::Convert(mCompatibilityLayer.GetModelviewMatrix(), params);
				break;
			case GL_PROJECTION_MATRIX:
				detail::Convert(mCompatibilityLayer.GetProjectionMatrix(), params);
				break;
			case GL_TEXTURE_MATRIX:
				detail::Convert(mCompatibilityLayer.GetTextureMatrix(), params);
				break;
			case GL_COLOR_MATRIX_STACK_DEPTH:
				detail::Convert(mCompatibilityLayer.GetColorMatrixStackDepth(), params);
				break;
			case GL_MODELVIEW_STACK_DEPTH:
				detail::Convert(mCompatibilityLayer.GetModelviewMatrixStackDepth(), params);
				break;
			case GL_PROJECTION_STACK_DEPTH:
				detail::Convert(mCompatibilityLayer.GetProjectionMatrixStackDepth(), params);
				break;
			case GL_TEXTURE_STACK_DEPTH:
				detail::Convert(mCompatibilityLayer.GetTextureMatrixStackDepth(), params);
				break;
			case GL_MAX_COLOR_MATRIX_STACK_DEPTH:
				detail::Convert(mCompatibilityLayer.GetColorMatrixStackMaxDepth(), params);
				break;
			case GL_MAX_MODELVIEW_STACK_DEPTH:
				detail::Convert(mCompatibilityLayer.GetModelviewMatrixStackMaxDepth(), params);
				break;
			case GL_MAX_PROJECTION_STACK_DEPTH:
				detail::Convert(mCompatibilityLayer.GetProjectionMatrixStackMaxDepth(), params);
				break;
			case GL_MAX_TEXTURE_STACK_DEPTH:
				detail::Convert(mCompatibilityLayer.GetTextureMatrixStackMaxDepth(), params);
				break;
			default:
				static std::unordered_set<GLenum> sUnimplemented;

				if (sUnimplemented.count(pname) <= 0)
				{
					std::cout
						<< "Unimplemented Get<" << typeid(T).name() << ">("
						<< std::hex << "0x" << pname
						<< ")." << std::endl;
					sUnimplemented.insert(pname);
				}

				detail::OriginalGet(pname, &params);
				break;
		}
	}

	template <typename T>
	void Context::Get(GLenum pname, GLuint index, T &params)
	{
		switch (pname)
		{
			// Extensions
			case GL_EXTENSIONS:
			{
				const auto &extensions = GetExtensionLayer()->GetActiveExtensions();

				if (index < extensions.size())
					detail::Convert(extensions[index].GetName().GetFullName(), params);
				else
				{
					detail::Convert(0, params);
					PushError(GL_INVALID_VALUE);
				}
			}
				break;

			// Shaders
			case GL_MAX_COMPUTE_WORK_GROUP_COUNT:
			{
				if (index < 3)
					detail::Convert(mShaderLayer.GetComputeStage()->GetDimension(index).GetMaxWorkGroupCount(), params);
				else
				{
					detail::Convert(0, params);
					PushError(GL_INVALID_VALUE);
				}
			}
				break;
			case GL_MAX_COMPUTE_WORK_GROUP_SIZE:
			{
				if (index < 3)
					detail::Convert(mShaderLayer.GetComputeStage()->GetDimension(index).GetMaxWorkGroupSize(), params);
				else
				{
					detail::Convert(0, params);
					PushError(GL_INVALID_VALUE);
				}
			}
				break;

			// TODO: Everything Implemented in Get(GLenum, T&).
			default:
				static std::unordered_set<GLenum> sUnimplemented;

				if (sUnimplemented.count(pname) <= 0)
				{
					std::cout
						<< "Unimplemented Get<" << typeid(T).name() << ">("
						<< std::hex << "0x" << pname
						<< ", " << "0x" << index
						<< ")." << std::endl;
					sUnimplemented.insert(pname);
				}

				return detail::OriginalGet(pname, index, &params);
		}
	}
}
}
}
}

#endif
