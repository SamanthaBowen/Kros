#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Context_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Context_hpp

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
#include "Extension.hpp"

#include "Convert.hpp"
#include "OriginalGet.hpp"

#include "IdentifiedObject.hpp"
#include "PointerObject.hpp"

#include "BufferObjects/BufferObjectLayer.hpp"
#include "Framebuffers/FramebufferLayer.hpp"
#include "Queries/QueryLayer.hpp"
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

namespace Unicorn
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
			std::vector<Extension> mExtensions;

			BufferObjectLayer mBufferObjectLayer;
			DebugLayer mDebugLayer;
			FramebufferLayer mFramebufferLayer;
			PostFragmentLayer mPostFragmentLayer;
			QueryLayer mQueryLayer;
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
			const std::vector<Extension> &GetExtensions();

			inline BufferObjectLayer *GetBufferObjectLayer()
			{
				return &mBufferObjectLayer;
			}

			inline DebugLayer *GetDebugLayer()
			{
				return &mDebugLayer;
			}

			inline FramebufferLayer *GetFramebufferLayer()
			{
				return &mFramebufferLayer;
			}

			inline QueryLayer *GetQueryLayer()
			{
				return &mQueryLayer;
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

			bool GetIsPrimitiveRestartEnabled();
			void SetIsPrimitiveRestartEnabled(bool enabled);

			// TODO: GetPrimitiveRestartIndex
			void SetPrimitiveRestartIndex(GLuint index);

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
		private:
			template <typename T>
			void Draw(T &&drawCommand);
	};

	/* TODO: Get
	 	// Basic Core
		GL_MAX_TEXTURE_UNITS // Deprecated to Compatability?
		GL_MAX_TEXTURE_COORDS
		GL_MAX_SAMPLES

		// Basic Compatibility
		GL_MAX_LIGHTS
		GL_MAX_CLIP_PLANES

		// Shader Stage Limits
		GL_MAX_<GEOMETRY/FRAGMENT/TESS_CONTROL/TESS_EVALUATION>_INPUT_COMPONENTS
		GL_MAX_VERTEX_ATTRIBS
		GL_MAX_TESS_PATCH_COMPONENTS
		GL_MAX_<stage/COMBINED>_ATOMIC_COUNTERS
		GL_MAX_<stage/COMBINED>_ATOMIC_COUNTER_BUFFERS
		GL_MAX_<stage>_UNIFORM_COMPONENTS
		GL_MAX_<VERTEX/FRAGMENT>_UNIFORM_VECTORS
		GL_MAX_<VERTEX/GEOMETRY>_VARYING_COMPONENTS_ARB
		GL_MAX_<stage/COMBINED>_TEXTURE_IMAGE_UNITS
		GL_MAX_<stage/COMBINED>_IMAGE_UNIFORMS
		GL_MAX_<VERTEX/GEOMETRY/TESS_CONTROL/TESS_EVALUATION>_OUTPUT_COMPONENTS
		GL_MAX_GEOMETRY_OUTPUT_VERTICES
		GL_MAX_<GEOMETRY/TESS_CONTROL>_TOTAL_OUTPUT_COMPONENTS
		GL_MAX_<bufferType>_BUFFER_BINDINGS
			GL_MAX_TRANSFORM_FEEDBACK_BUFFERS (should be _BINDINGS despite misnomer)

		// Tess Weirdness
		GL_PATCH_VERTICES
		GL_MAX_TESS_GEN_LEVEL

		// Uncategorized Weirdness

		GL_MAX_CULL_DISTANCES
		GL_MAX_COMBINED_CLIP_AND_CULL_DISTANCES
		GL_MAX_TRANSFORM_FEEDBACK_INTERLEAVED_COMPONENTS

		GL_MAX_TEXTURE_IMAGE_UNITS
		GL_MAX_IMAGE_UNITS
		GL_MIN_PROGRAM_TEXEL_OFFSET
		GL_MAX_PROGRAM_TEXEL_OFFSET

		GL_MAX_VARYING_VECTORS
		GL_MAX_VARYING_FLOATS

		GL_MAX_COMBINED_IMAGE_UNITS_AND_FRAGMENT_OUTPUTS
		GL_MAX_IMAGE_SAMPLES

	*/

	template <typename T>
	void Context::Get(GLenum pname, T &params)
	{
		switch (pname)
		{
			// Context Info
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
			case GL_NUM_EXTENSIONS:
				detail::Convert(GetExtensions().size(), params);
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
				detail::Convert(mBufferObjectLayer.GetBufferObjectTargetByBindingName(pname).GetCurrent().Id, params);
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
				detail::Convert(mBufferObjectLayer.GetBufferObjectTargetByRangeSizeName(pname).GetRangeSize(), params);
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

	/* TODO: GetByIndex
		GL_EXTENSIONS

		GL_MAX_COMPUTE_WORK_GROUP_COUNT
		GL_MAX_COMPUTE_WORK_GROUP_SIZE
	*/

	template <typename T>
	void Context::Get(GLenum pname, GLuint index, T &params)
	{
		switch (pname)
		{
			// Context
			case GL_EXTENSIONS:
			{
				const auto &extensions = GetExtensions();

				if (index < extensions.size())
					detail::Convert(extensions[index].Name, params);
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
