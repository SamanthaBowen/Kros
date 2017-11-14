#include "Context.hpp"

#include <iostream>
#include <glm/gtc/matrix_transform.hpp>

#include "Originals/gl_core.hpp"

using namespace std;
using namespace glm;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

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
	mShaderLayer(this),
	mCompatibilityLayer(this)
{
}

bool Context::GetIsEnabled(GLenum capability)
{
	switch (capability)
	{
		case GL_DEPTH_TEST:
			return mPostFragmentLayer.GetIsDepthTestEnabled();
		default:
			return Originals::gl_core::IsEnabled(capability) != GL_FALSE;
	}
}

bool Context::GetIsEnabled(GLenum capability, GLuint index)
{
	switch (capability)
	{
		case GL_DEPTH_TEST:
			// TODO: Should an error occur since index is nonsense?
			return mPostFragmentLayer.GetIsDepthTestEnabled();
		default:
			return Originals::gl_core::IsEnabledi(capability, index) != GL_FALSE;
	}
}

void Context::SetIsEnabled(GLenum capability, bool isEnabled)
{
	switch (capability)
	{
		case GL_DEPTH_TEST:
			mPostFragmentLayer.SetIsDepthTestEnabled(isEnabled);
			break;
		default:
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
		case GL_DEPTH_TEST:
			// TODO: Should an error occur since index is nonsense?
			mPostFragmentLayer.SetIsDepthTestEnabled(isEnabled);
			break;
		default:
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

void Context::SetPrimitiveRestartIndex(GLuint index)
{
	Originals::gl_core::PrimitiveRestartIndex(index);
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
