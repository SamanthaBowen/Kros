#include "Context.hpp"

#include <iostream>
#include <glm/gtc/matrix_transform.hpp>

#include "Originals/gl_core.hpp"

using namespace std;
using namespace glm;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

Context *Context::CurrentContext = new Context();

void Context::OriginalGet(GLenum pname, GLboolean *params)
{
	Originals::gl_core::GetBooleanv(pname, params);
}

void Context::OriginalGet(GLenum pname, GLdouble *params)
{
	Originals::gl_core::GetDoublev(pname, params);
}

void Context::OriginalGet(GLenum pname, GLfloat *params)
{
	Originals::gl_core::GetFloatv(pname, params);
}

void Context::OriginalGet(GLenum pname, GLint *params)
{
	Originals::gl_core::GetIntegerv(pname, params);
}

void Context::OriginalGet(GLenum pname, GLuint *params)
{
	Originals::gl_core::GetIntegerv(pname, reinterpret_cast<GLint*>(params));
}

void Context::OriginalGet(GLenum pname, GLint64 *params)
{
	Originals::gl_core::GetInteger64v(pname, params);
}

void Context::OriginalGet(GLenum pname, GLvoid **params)
{
	Originals::gl_core::GetPointerv(pname, params);
}

void Context::OriginalGet(GLenum pname, const GLubyte **params)
{
	*params = Originals::gl_core::GetString(pname);
}

void Context::OriginalGet(GLenum pname, GLuint index, GLboolean *params)
{
	Originals::gl_core::GetBooleani_v(pname, index, params);
}

void Context::OriginalGet(GLenum pname, GLuint index, GLdouble *params)
{
	Originals::gl_core::GetDoublei_v(pname, index, params);
}

void Context::OriginalGet(GLenum pname, GLuint index, GLfloat *params)
{
	Originals::gl_core::GetFloati_v(pname, index, params);
}

void Context::OriginalGet(GLenum pname, GLuint index, GLint *params)
{
	Originals::gl_core::GetIntegeri_v(pname, index, params);
}

void Context::OriginalGet(GLenum pname, GLuint index, GLint64 *params)
{
	Originals::gl_core::GetInteger64i_v(pname, index, params);
}

void Context::OriginalGet(GLenum pname, GLuint index, const GLubyte **params)
{
	*params = Originals::gl_core::GetStringi(pname, index);
}

Context::Context() :
	mShaderLayer(this),
	mCompatabilityLayer(this),
	mCurrentDrawFramebuffer(0),
	mCurrentReadFramebuffer(0)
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

GLuint Context::GetCurrentDrawFramebuffer()
{
	return mCurrentDrawFramebuffer;
}

void Context::SetCurrentDrawFramebuffer(GLuint framebuffer)
{
	// TODO: Error Checking
	Originals::gl_core::BindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
	OriginalGet(GL_DRAW_FRAMEBUFFER_BINDING, &mCurrentDrawFramebuffer);

	mShaderLayer.UpdateReservedUniforms();
}

GLuint Context::GetCurrentReadFramebuffer()
{
	return mCurrentReadFramebuffer;
}

void Context::SetCurrentReadFramebuffer(GLuint framebuffer)
{
	// TODO: Error Checking
	Originals::gl_core::BindFramebuffer(GL_READ_FRAMEBUFFER, framebuffer);
	OriginalGet(GL_READ_FRAMEBUFFER_BINDING, &mCurrentReadFramebuffer);
}

void Context::SetCurrentFramebuffer(GLuint framebuffer)
{
	// TODO: Error Checking
	Originals::gl_core::BindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	OriginalGet(GL_DRAW_FRAMEBUFFER_BINDING, &mCurrentDrawFramebuffer);
	OriginalGet(GL_READ_FRAMEBUFFER_BINDING, &mCurrentReadFramebuffer);

	mShaderLayer.UpdateReservedUniforms();
}

void Context::DrawArrays(GLenum mode, GLint first, GLuint count)
{
	Draw([=]() { Originals::gl_core::DrawArrays(mode, first, count); });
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

template <typename T>
void Context::Draw(T &&drawCommand)
{
	auto framebuffer = GetCurrentDrawFramebuffer();

	if (framebuffer != 0)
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

		{
			auto view = glm::lookAt(vec3(1.0f, 0.0f, 1.5f), vec3(-1.0f, 0.0f, 0.0f), up);
			auto newProjection = glm::perspective(glm::radians(90.0f), width/height, 0.5f, 3.0f);
			auto m = newProjection * view * inverse(originalProjection);
			m = glm::scale(m, vec3(1.0f, 1.0f, -1.0f));

			mShaderLayer.SetPostProjectionMatrix(m);
			drawCommand();
		}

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
