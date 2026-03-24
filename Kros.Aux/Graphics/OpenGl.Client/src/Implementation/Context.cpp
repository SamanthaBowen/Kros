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

#include "Context.hpp"

#include <iostream>
#include <glm/gtc/matrix_transform.hpp>

#include "Originals/gl_core.hpp"

using namespace std;
using namespace glm;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static Context *gCurrentContext = nullptr;

bool Context::HasCurrent()
{
	return gCurrentContext != nullptr;
}

Context *Context::GetCurrent()
{
	if (!gCurrentContext)
		throw logic_error("Current context does not exist.");

	return gCurrentContext;
}

void Context::SetCurrent(Context *context)
{
	gCurrentContext = context;
}

Context::Context() :
	mFramebufferLayer(this),
	mRenderbufferLayer(this),
	mShaderLayer(this),
	mCompatibilityLayer(this)
{
	// Version

	const GLubyte *versionName;
	OriginalGet(GL_VERSION, &versionName);
	mVersion.Name = string((const char *)(versionName));

	OriginalGet(GL_MAJOR_VERSION, &mVersion.Major);
	OriginalGet(GL_MINOR_VERSION, &mVersion.Minor);

	cout << "Kros OpenGL Version: \"" << mVersion.Name << "\" " << mVersion.Major << "." << mVersion.Minor << endl;
}

const Version &Context::GetVersion()
{
	return mVersion;
}

Context::Flags Context::GetFlags()
{
	Flags flags;
	OriginalGet(GL_CONTEXT_FLAGS, (int*)(&flags));

	return flags;
}

Context::ProfileMask Context::GetProfileMask()
{
	ProfileMask profileMask;
	OriginalGet(GL_CONTEXT_PROFILE_MASK, (int*)(&profileMask));

	return profileMask;
	//return Context::ProfileMask::CoreProfile;
}

// TODO: Clip Distances
// TODO: Enable GL_CLIP_DISTANCE<N>...
// TODO: Get GL_MAX_CLIP_DISTANCES

// TODO: Compatibility Enable GL_TEXTURE_2D / GL_TEXTURE_* ?

bool Context::GetIsEnabled(GLenum capability)
{
	switch (capability)
	{
		case GL_BLEND:
			return mPostFragmentLayer.GetIsBlendEnabled();
		case GL_COLOR_LOGIC_OP:
			return mPostFragmentLayer.GetIsLogicOpEnabled();
		case GL_CULL_FACE:
			return mRasterizationLayer.GetIsFaceCullingEnabled();
		case GL_DEBUG_OUTPUT:
			return mDebugLayer.GetIsDebugOutputEnabled();
		case GL_DEPTH_TEST:
			return mPostFragmentLayer.GetIsDepthTestEnabled();
		case GL_DITHER:
			return mPostFragmentLayer.GetIsDitheringEnabled();
		case GL_FRAMEBUFFER_SRGB:
			return mFramebufferLayer.GetIsSrgbEnabled();
		case GL_MULTISAMPLE:
			return mPostFragmentLayer.GetIsMutlisamplingEnabled();
		case GL_POLYGON_OFFSET_FILL:
			return mRasterizationLayer.GetIsPolygonOffsetFillEnabled();
		case GL_POLYGON_OFFSET_LINE:
			return mRasterizationLayer.GetIsPolygonOffsetLineEnabled();
		case GL_POLYGON_OFFSET_POINT:
			return mRasterizationLayer.GetIsPolygonOffsetPointEnabled();
		case GL_PRIMITIVE_RESTART:
			return GetIsPrimitiveRestartEnabled();
		case GL_PROGRAM_POINT_SIZE:
			return mShaderLayer.GetIsPointSizeEnabled();
		case GL_RASTERIZER_DISCARD:
			return mRasterizationLayer.GetIsDiscardAllEnabled();
		case GL_SAMPLE_ALPHA_TO_COVERAGE:
			return mPostFragmentLayer.GetIsSampleAlphaToCoverageEnabled();
		case GL_SAMPLE_COVERAGE:
			return mPostFragmentLayer.GetIsSampleCoverageEnabled();
		case GL_SAMPLE_MASK:
			return mPostFragmentLayer.GetIsSampleMaskEnabled();
		case GL_SCISSOR_TEST:
			return mViewportLayer.GetIsScissorTestEnabled();
		case GL_STENCIL_TEST:
			return mPostFragmentLayer.GetIsStencilTestEnabled();
		case GL_TEXTURE_CUBE_MAP_SEAMLESS:
			return mTextureLayer.GetIsSeamlessCubeMapEnabled();
		default:
			static std::unordered_set<GLenum> sUnimplemented;

			if (sUnimplemented.count(capability) <= 0)
			{
				std::cout
					<< "Unimplemented GetIsEnabled("
					<< std::hex << "0x" << capability
					<< ")." << std::endl;
				sUnimplemented.insert(capability);
			}

			return Originals::gl_core::IsEnabled(capability) != GL_FALSE;
	}
}

bool Context::GetIsEnabled(GLenum capability, GLuint index)
{
	switch (capability)
	{
		case GL_BLEND:
			return mPostFragmentLayer.GetIsBufferBlendEnabled(index);
		case GL_SCISSOR_TEST:
			return mViewportLayer.GetViewport(index).GetIsScissorTestEnabled();
		case GL_COLOR_LOGIC_OP:
		case GL_CULL_FACE:
		case GL_DEBUG_OUTPUT:
		case GL_DEPTH_TEST:
		case GL_DITHER:
		case GL_FRAMEBUFFER_SRGB:
		case GL_MULTISAMPLE:
		case GL_POLYGON_OFFSET_FILL:
		case GL_POLYGON_OFFSET_LINE:
		case GL_POLYGON_OFFSET_POINT:
		case GL_PRIMITIVE_RESTART:
		case GL_PROGRAM_POINT_SIZE:
		case GL_RASTERIZER_DISCARD:
		case GL_SAMPLE_ALPHA_TO_COVERAGE:
		case GL_SAMPLE_COVERAGE:
		case GL_SAMPLE_MASK:
		case GL_STENCIL_TEST:
		case GL_TEXTURE_CUBE_MAP_SEAMLESS:
			// TODO: Should an error occur since index is nonsense?
			if (index == 0)
				return GetIsEnabled(capability);
			[[fallthrough]];
		default:
			static std::unordered_set<GLenum> sUnimplemented;

			if (sUnimplemented.count(capability) <= 0)
			{
				std::cout
					<< "Unimplemented GetIsEnabled("
					<< std::hex << "0x" << capability
					<< ", " << "0x" << index
					<< ")." << std::endl;
				sUnimplemented.insert(capability);
			}

			return Originals::gl_core::IsEnabledi(capability, index) != GL_FALSE;
	}
}

void Context::SetIsEnabled(GLenum capability, bool isEnabled)
{
	switch (capability)
	{
		case GL_BLEND:
			mPostFragmentLayer.SetIsBlendEnabled(isEnabled);
			break;
		case GL_COLOR_LOGIC_OP:
			mPostFragmentLayer.SetIsLogicOpEnabled(isEnabled);
			break;
		case GL_CULL_FACE:
			mRasterizationLayer.SetIsFaceCullingEnabled(isEnabled);
			break;
		case GL_DEBUG_OUTPUT:
			mDebugLayer.SetIsDebugOutputEnabled(isEnabled);
			break;
		case GL_DEPTH_TEST:
			mPostFragmentLayer.SetIsDepthTestEnabled(isEnabled);
			break;
		case GL_DITHER:
			mPostFragmentLayer.SetIsDitheringEnabled(isEnabled);
			break;
		case GL_FRAMEBUFFER_SRGB:
			mFramebufferLayer.SetIsSrgbEnabled(isEnabled);
			break;
		case GL_MULTISAMPLE:
			mPostFragmentLayer.SetIsMultisamplingEnabled(isEnabled);
			break;
		case GL_POLYGON_OFFSET_FILL:
			mRasterizationLayer.SetIsPolygonOffsetFillEnabled(isEnabled);
			break;
		case GL_POLYGON_OFFSET_LINE:
			mRasterizationLayer.SetIsPolygonOffsetLineEnabled(isEnabled);
			break;
		case GL_POLYGON_OFFSET_POINT:
			mRasterizationLayer.SetIsPolygonOffsetPointEnabled(isEnabled);
			break;
		case GL_PRIMITIVE_RESTART:
			SetIsPrimitiveRestartEnabled(isEnabled);
			break;
		case GL_PROGRAM_POINT_SIZE:
			mShaderLayer.SetIsPointSizeEnabled(isEnabled);
			break;
		case GL_RASTERIZER_DISCARD:
			mRasterizationLayer.SetIsDiscardAllEnabled(isEnabled);
			break;
		case GL_SAMPLE_ALPHA_TO_COVERAGE:
			mPostFragmentLayer.SetIsSampleAlphaToCoverageEnabled(isEnabled);
			break;
		case GL_SAMPLE_COVERAGE:
			mPostFragmentLayer.SetIsSampleCoverageEnabled(isEnabled);
			break;
		case GL_SAMPLE_MASK:
			mPostFragmentLayer.SetIsSampleMaskEnabled(isEnabled);
			break;
		case GL_SCISSOR_TEST:
			mViewportLayer.SetIsScissorTestEnabled(isEnabled);
			break;
		case GL_STENCIL_TEST:
			mPostFragmentLayer.SetIsStencilTestEnabled(isEnabled);
			break;
		case GL_TEXTURE_CUBE_MAP_SEAMLESS:
			mTextureLayer.SetIsSeamlessCubeMapEnabled(isEnabled);
			break;
		default:
			static std::unordered_set<GLenum> sUnimplemented;

			if (sUnimplemented.count(capability) <= 0)
			{
				std::cout
					<< "Unimplemented SetIsEnabled("
					<< std::hex << "0x" << capability
					<< ")." << std::endl;
				sUnimplemented.insert(capability);
			}

			if (isEnabled)
				return Originals::gl_core::Enable(capability);
			else
				return Originals::gl_core::Disable(capability);
	}
}

void Context::SetIsEnabled(GLenum capability, GLuint index, bool isEnabled)
{
	switch (capability)
	{
		case GL_BLEND:
			mPostFragmentLayer.SetIsBufferBlendEnabled(index, isEnabled);
			break;
		case GL_SCISSOR_TEST:
			mViewportLayer.GetViewport(index).SetIsScissorTestEnabled(isEnabled);
			break;
		case GL_COLOR_LOGIC_OP:
		case GL_CULL_FACE:
		case GL_DEBUG_OUTPUT:
		case GL_DEPTH_TEST:
		case GL_DITHER:
		case GL_FRAMEBUFFER_SRGB:
		case GL_MULTISAMPLE:
		case GL_POLYGON_OFFSET_FILL:
		case GL_POLYGON_OFFSET_LINE:
		case GL_POLYGON_OFFSET_POINT:
		case GL_PRIMITIVE_RESTART:
		case GL_PROGRAM_POINT_SIZE:
		case GL_RASTERIZER_DISCARD:
		case GL_SAMPLE_ALPHA_TO_COVERAGE:
		case GL_SAMPLE_COVERAGE:
		case GL_SAMPLE_MASK:
		case GL_STENCIL_TEST:
		case GL_TEXTURE_CUBE_MAP_SEAMLESS:
			// TODO: Should an error occur since index is nonsense?
			if (index == 0)
			{
				SetIsEnabled(capability, isEnabled);
				break;
			}
			[[fallthrough]];
		default:
			static std::unordered_set<GLenum> sUnimplemented;

			if (sUnimplemented.count(capability) <= 0)
			{
				std::cout
					<< "Unimplemented SetIsEnabled("
					<< std::hex << "0x" << capability
					<< ", " << "0x" << index
					<< ")." << std::endl;
				sUnimplemented.insert(capability);
			}

			if (isEnabled)
				return Originals::gl_core::Enablei(capability, index);
			else
				return Originals::gl_core::Disablei(capability, index);
	}
}

void Context::PushError(GLenum error)
{
	mErrorStack.push(error);
}

GLenum Context::PeekError()
{
	auto error = PopError();
	PushError(error);
	return error;
}

GLenum Context::PopError()
{
	if (mErrorStack.size() > 0)
	{
		auto error = mErrorStack.top();
		mErrorStack.pop();
		return error;
	}
	else
		return Originals::gl_core::GetError();
}

GLenum Context::PopGraphicsResetStatus()
{
	return Originals::gl_core::GetGraphicsResetStatus();
}

GLsizei Context::GetMaxSamples()
{
	GLsizei maxSamples;

	OriginalGet(GL_MAX_SAMPLES, &maxSamples);
	return maxSamples;
}

bool Context::GetIsPrimitiveRestartEnabled()
{
	return Originals::gl_core::IsEnabled(GL_PRIMITIVE_RESTART);
}

void Context::SetIsPrimitiveRestartEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_PRIMITIVE_RESTART);
	else
		Originals::gl_core::Disable(GL_PRIMITIVE_RESTART);
}

void Context::SetPrimitiveRestartIndex(GLuint index)
{
	Originals::gl_core::PrimitiveRestartIndex(index);
}

void Context::SetProvokingVertexMode(GLenum mode)
{
	Originals::gl_core::ProvokingVertex(mode);
}

void Context::DrawArrays(GLenum mode, GLint first, GLuint count)
{
	//Draw([=]() { Originals::gl_core::DrawArrays(mode, first, count); });
	DrawArrayInstances(mode, first, count, 0, 1);
}

void Context::DrawArrayInstances(GLenum mode, GLuint first, GLuint count, GLuint baseInstance, GLsizei instanceCount)
{
	Draw([=]() { Originals::gl_core::DrawArraysInstancedBaseInstance(mode, first, count, instanceCount, baseInstance); });
}

void Context::DrawElements(GLenum mode, GLsizei count, GLenum type, ptrdiff_t indicies)
{
	Draw([=]() { Originals::gl_core::DrawElements(mode, count, type, (const void *)(indicies)); });
}

void Context::DrawElements(GLenum mode, GLsizei count, GLenum type, ptrdiff_t indicies, GLint baseVertex)
{
	Draw([=]() { Originals::gl_core::DrawElementsBaseVertex(mode, count, type, (const void *)(indicies), baseVertex); });
}

void Context::DrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, ptrdiff_t indicies)
{
	Draw([=]() { Originals::gl_core::DrawRangeElements(mode, start, end, count, type, (const void *)(indicies)); });
}

void Context::DrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, ptrdiff_t indicies, GLint baseVertex)
{
	Draw([=]() { Originals::gl_core::DrawRangeElementsBaseVertex(mode, start, end, count, type, (const void *)(indicies), baseVertex); });
}

#include <unordered_set>

template <typename T>
void Context::Draw(T &&drawCommand)
{
	mShaderLayer.UpdateReservedUniforms();
	auto framebuffer = mFramebufferLayer.GetDrawFramebufferTarget().GetCurrent().Id;

	if (framebuffer == 0)
	{
		//Originals::gl_core::Clear(GL_DEPTH_BUFFER_BIT);

		//auto oldDepthTestEnabled = mPostFragmentLayer.GetIsDepthTestEnabled();
		//auto oldDepthFunction = mPostFragmentLayer.GetDepthFunction();

		//mPostFragmentLayer.SetIsDepthTestEnabled(true);
		//mPostFragmentLayer.SetDepthFunction(GL_LESS);

		float width = 1.0; // mContext->GetViewport().GetAspectRatio()
		constexpr float height = 1.0;

		auto originalProjection = mat4();
		const auto up = vec3(0.0f, 1.0f, 0.0f);

		{
			auto view = glm::lookAt(vec3(-1.0f, 0.0f, 1.5f), vec3(1.0f, 0.0f, 0.0f), up);
			auto newProjection = glm::perspective(glm::radians(90.0f), width/height, 0.5f, 3.0f);
			auto m = newProjection * view * inverse(originalProjection);
			m = glm::scale(m, vec3(1.0f, 1.0f, -1.0f));

			mShaderLayer.SetPostProjectionMatrix(m);
			drawCommand();
		}

		/*{
			auto view = glm::lookAt(vec3(1.0f, 0.0f, 1.5f), vec3(-1.0f, 0.0f, 0.0f), up);
			auto newProjection = glm::perspective(glm::radians(90.0f), width/height, 0.5f, 3.0f);
			auto m = newProjection * view * inverse(originalProjection);
			m = glm::scale(m, vec3(1.0f, 1.0f, -1.0f));

			mShaderLayer.SetPostProjectionMatrix(m);
			drawCommand();
		}*/

		//mShaderLayer.SetPostProjectionMatrix(mat4());
		//drawCommand();

		//mPostFragmentLayer.SetIsDepthTestEnabled(oldDepthTestEnabled);
		//mPostFragmentLayer.SetDepthFunction(oldDepthFunction);
	}
	else
	{
		mShaderLayer.SetPostProjectionMatrix(mat4());
		drawCommand();
	}
}
