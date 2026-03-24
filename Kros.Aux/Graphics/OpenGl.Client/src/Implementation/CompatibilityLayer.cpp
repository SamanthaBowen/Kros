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

#include "CompatibilityLayer.hpp"

#include <stdexcept>
#include "Implementation/Context.hpp"
#include "Originals/gl_compatibility.hpp"

using namespace std;
using namespace glm;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

inline static void LoadMatrix(const glm::dmat4 &matrix)
{
	double cmatrix[16];

	for (size_t i = 0; i < 16; ++i)
		cmatrix[i] = matrix[i / 4][i % 4];

	Originals::gl_compatibility::LoadMatrixd(cmatrix);
}

inline dmat4 CompatibilityLayer::GetMatrix(const CompatibilityLayer::MatrixStack &matrixStack)
{
	return matrixStack.top();
}

inline size_t CompatibilityLayer::GetMatrixStackDepth(const CompatibilityLayer::MatrixStack &matrixStack)
{
	return matrixStack.size();
}

CompatibilityLayer::CompatibilityLayer(Context *context) :
	mContext(context),
	mMatrixMode(GL_MODELVIEW)
{
	mColorMStack.emplace();
	mModelviewMStack.emplace();
	mProjectionMStack.emplace();
	mTextureMStack.emplace();
}

void CompatibilityLayer::UpdateCurrentMatrixStack()
{
	switch (mMatrixMode)
	{
		case GL_PROJECTION:
			LoadMatrix(mPostProjectionTransform * mProjectionMStack.top() * mPreProjectionTransform);
			break;
		default:
			LoadMatrix(GetCurrentMatrixStack().top());
			break;
	}
}

inline CompatibilityLayer::MatrixStack &CompatibilityLayer::GetCurrentMatrixStack()
{
	switch (mMatrixMode)
	{
		case GL_COLOR_MATRIX:
			return mColorMStack;
			break;
		case GL_MODELVIEW:
			return mModelviewMStack;
			break;
		case GL_PROJECTION:
			return mProjectionMStack;
			break;
		case GL_TEXTURE_MATRIX:
			return mTextureMStack;
			break;
	}

	throw logic_error("Invalid Matrix Mode");
}

void CompatibilityLayer::SetPreProjectionTransform(const dmat4 &preProjectionTransform)
{
	// TODO: Error checking.
	mPreProjectionTransform = preProjectionTransform;

	Originals::gl_compatibility::MatrixMode(GL_PROJECTION);
	LoadMatrix(mPostProjectionTransform * mProjectionMStack.top() * mPreProjectionTransform);
	Originals::gl_compatibility::MatrixMode(mMatrixMode);
}

void CompatibilityLayer::SetPostProjectionTransform(const dmat4 &postProjectionTransform)
{
	// TODO: Error checking.
	mPostProjectionTransform = postProjectionTransform;

	Originals::gl_compatibility::MatrixMode(GL_PROJECTION);
	LoadMatrix(mPostProjectionTransform * mProjectionMStack.top() * mPreProjectionTransform);
	Originals::gl_compatibility::MatrixMode(mMatrixMode);
}

GLenum CompatibilityLayer::GetCurrentMatrixMode() const
{
	return mMatrixMode;
}

void CompatibilityLayer::SetCurrentMatrixMode(GLenum matrixMode)
{
	mMatrixMode = matrixMode;
	Originals::gl_compatibility::MatrixMode(matrixMode);
}

dmat4 CompatibilityLayer::GetColorMatrix() const { return GetMatrix(mColorMStack); }
size_t CompatibilityLayer::GetColorMatrixStackDepth() const { return GetMatrixStackDepth(mColorMStack); }

size_t CompatibilityLayer::GetColorMatrixStackMaxDepth() const
{
	return 64;
}

dmat4 CompatibilityLayer::GetModelviewMatrix() const { return GetMatrix(mModelviewMStack); }
size_t CompatibilityLayer::GetModelviewMatrixStackDepth() const { return GetMatrixStackDepth(mModelviewMStack); }

size_t CompatibilityLayer::GetModelviewMatrixStackMaxDepth() const
{
	return 64;
}

dmat4 CompatibilityLayer::GetProjectionMatrix() const { return GetMatrix(mProjectionMStack); }
size_t CompatibilityLayer::GetProjectionMatrixStackDepth() const { return GetMatrixStackDepth(mProjectionMStack); }

size_t CompatibilityLayer::GetProjectionMatrixStackMaxDepth() const
{
	return 64;
}

dmat4 CompatibilityLayer::GetTextureMatrix() const { return GetMatrix(mTextureMStack); }
size_t CompatibilityLayer::GetTextureMatrixStackDepth() const { return GetMatrixStackDepth(mTextureMStack); }

size_t CompatibilityLayer::GetTextureMatrixStackMaxDepth() const
{
	return 64;
}

dmat4 CompatibilityLayer::GetCurrentMatrix()
{
	return GetCurrentMatrixStack().top();
}

void CompatibilityLayer::SetCurrentMatrix(const dmat4 &matrix)
{
	auto &currentStack = GetCurrentMatrixStack();

	currentStack.top() = matrix;
	UpdateCurrentMatrixStack();
}

void CompatibilityLayer::PushCurrentMatrix()
{
	auto &currentStack = GetCurrentMatrixStack();
	auto duplicate = currentStack.top();
	currentStack.push(duplicate);
}

void CompatibilityLayer::PopCurrentMatrix()
{
	auto &currentStack = GetCurrentMatrixStack();

	if (currentStack.size() > 1)
	{
		currentStack.pop();
		UpdateCurrentMatrixStack();
	}
	else
		mContext->PushError(GL_STACK_UNDERFLOW);
}
