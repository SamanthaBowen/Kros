#include "MovableText.hpp"

#include <OgreFontManager.h>
#include <OgreHardwareBufferManager.h>
#include <OgreMaterialManager.h>
#include <OgreNode.h>
#include <OgreRoot.h>
#include <OgreTechnique.h>

using namespace std;

using namespace Ogre;

using namespace Unicorn::Xr::detail;

MovableText::MovableText() :
	mNeedsUpdate(false),
	mCharacterHeight(),
	mLineHeightRatio(),
	mColour(),
	mDoubleSided(true),
	mMultiline(true),
	mLineCount(0),
	mMaxWidth(0),
	mMaxHeight(0),
	mNonspacesCount()
{
	mMaterial.reset();
}

Ogre::Real MovableText::GetMaxWidth() const
{
	return mMaxWidth;
}

Ogre::Real MovableText::GetMaxHeight() const
{
	return mMaxHeight;
}

Ogre::Vector3 MovableText::GetCaretPosition(size_t line, size_t lineChar, const u32string &lineText) const
{
	if (!mFont)
		return Ogre::Vector3::ZERO;

	Ogre::Real leftOffset = 0;

	for (size_t i = 0; i < lineChar; ++i)
		leftOffset += GetCharacterWidthImpl(lineText[i]);

	Ogre::Real lineWidth = leftOffset;

	for (size_t i = lineChar; i < lineText.size(); ++i)
		lineWidth += GetCharacterWidthImpl(lineText[i]);

	Ogre::Real top = (0.5 - mAlignment.y/2) * mMaxHeight;
	Ogre::Real left = (-0.5 - mAlignment.x/2) * lineWidth;
	Ogre::Real lineHeight = mCharacterHeight * mLineHeightRatio;

	return
		Ogre::Vector3
		(
			left + leftOffset,
			top - line * lineHeight - mCharacterHeight/2,
			0
		);
}

pair<size_t, size_t> MovableText::GetCaretLineAndLineChar(const Ogre::Vector3 &position) const
{
	const Ogre::Real top = (0.5 - mAlignment.y/2) * mMaxHeight;
	const Ogre::Real lineHeight = mCharacterHeight * mLineHeightRatio;

	size_t lineStart = 0;
	Ogre::Real lineTop = top;

	for (size_t line = 0; line < mLineCount; ++line)
	{
		Ogre::Real lineWidth = 0;
		size_t lineLength = 0;

		if (mMultiline)
		{
			for (size_t i = lineStart; i < mTextUtf32.length(); ++i)
			{
				const auto ucp = mTextUtf32[i];

				if (ucp == U'\n')
					break;
				else
				{
					lineWidth += GetCharacterWidthImpl(ucp);
					++lineLength;
				}
			}
		}
		else
		{
			for (size_t i = lineStart; i < mTextUtf32.length(); ++i)
			{
				const auto ucp = mTextUtf32[i];

				lineWidth += GetCharacterWidthImpl(ucp);
				++lineLength;
			}
		}

		if (lineTop - mCharacterHeight - (mCharacterHeight * (mLineHeightRatio - 1))/2 < position.y || line == mLineCount - 1)
		{
			Ogre::Vector3 lineLeft = Vector3((-0.5 - mAlignment.x/2) * lineWidth, lineTop, 0);
			const auto lineText = u32string_view(mTextUtf32.data() + lineStart, lineLength);

			for (size_t lineChar = 0; lineChar < lineText.size(); ++lineChar)
			{
				const auto current = lineText[lineChar];

				Ogre::Real charWidth = GetCharacterWidthImpl(current);

				if (position.x < lineLeft.x + charWidth/2)
					return make_pair(line, lineChar);

				lineLeft.x += charWidth;
			}

			return make_pair(line, lineText.size());
		}

		// Add length and length of '\n'.
		lineStart += lineLength + 1;
		lineTop -= lineHeight;
	}

	return make_pair(u32string::npos, u32string::npos);
}

bool MovableText::GetMutliline() const
{
	return mMultiline;
}

void MovableText::SetFont(const FontPtr &font)
{
	mFont = font;
	mFont->load();

	if (mMaterial)
	{
		MaterialManager::getSingleton().remove(mMaterial->getName());
		mMaterial.reset();
	}

	mMaterial = mFont->getMaterial()->clone(mName + "Material");
	if (!mMaterial->isLoaded())
		mMaterial->load();

	Technique *t0 = mMaterial->getTechnique(0);
	Pass *p0 = t0->getPass(0);

	if (auto tus = p0->getTextureUnitState(0))
		tus->setTextureFiltering(Ogre::TFO_NONE);

	p0->setVertexProgram("Text_v");
	p0->setFragmentProgram("Text_f");

	mMaterial->setDepthCheckEnabled(true);
	mMaterial->setDepthBias(1.0,1.0);
	mMaterial->setDepthWriteEnabled(false);

	mNeedsUpdate = true;

	UpdateTextInfo();

	if (!mRenderOp.vertexData)
		WriteLogicial(mTextUtf32);
}

void MovableText::SetFont(const Ogre::String &fontName)
{
	SetFont(Ogre::FontManager::getSingleton().getByName(fontName));
}

void MovableText::SetCharacterHeight(Real characterHeight)
{
	mCharacterHeight = characterHeight;
	mNeedsUpdate = true;
}

void MovableText::SetLineHeightRatio(Real lineHeightRatio)
{
	mLineHeightRatio = lineHeightRatio;
	mNeedsUpdate = true;
}

void MovableText::SetAlignment(const Vector2 &alignment)
{
	mAlignment = alignment;
	mNeedsUpdate = true;
}

void MovableText::SetColour(const ColourValue &colour)
{
	//Root::getSingleton().convertColourValue(colour, &mColour);
	mColour = colour;
	mNeedsUpdate = true;
}

void MovableText::SetDoubleSided(bool doubleSided)
{
	mDoubleSided = doubleSided;
	mNeedsUpdate = true;
}

void MovableText::SetMultiline(bool multiline)
{
	mMultiline = multiline;
	mNeedsUpdate = true;
}

void MovableText::SetText(const std::u32string &textUtf32)
{
	mTextUtf32 = textUtf32;
	mNeedsUpdate = true;

	if (mFont)
	{
		UpdateTextInfo();

		if (!mRenderOp.vertexData)
			WriteLogicial(mTextUtf32);
	}
}

void MovableText::SetText(std::u32string &&textUtf32)
{
	mTextUtf32 = std::move(textUtf32);
	mNeedsUpdate = true;

	if (mFont)
	{
		UpdateTextInfo();

		if (!mRenderOp.vertexData)
			WriteLogicial(mTextUtf32);
	}
}

void MovableText::getRenderOperation(Ogre::RenderOperation& op)
{
	if (mNeedsUpdate)
		WriteLogicial(mTextUtf32);

	return SimpleRenderable::getRenderOperation(op);
}

Ogre::Real MovableText::getSquaredViewDepth(const Camera *cam) const
{
	return mParentNode->getSquaredViewDepth(cam);
}

Ogre::Real MovableText::getBoundingRadius() const
{
	auto box = getBoundingBox();
	const auto &mn = box.getMinimum();
	const auto &mx = box.getMaximum();

	Ogre::Real x = max(abs(mn.x), abs(mx.x));
	Ogre::Real y = max(abs(mn.y), abs(mx.y));
	Ogre::Real z = max(abs(mn.z), abs(mx.z));

	return Ogre::Vector3(x, y, z).length();
}

Ogre::Real MovableText::GetCharacterWidth(char32_t ucp) const
{
	if (mFont)
		return GetCharacterWidthImpl(ucp);
	else
		return 0;
}

Ogre::Real MovableText::GetCharacterWidthImpl(char32_t ucp) const
{
	switch (ucp)
	{
		case U' ':
			return mFont->getGlyphAspectRatio(U'_') * mCharacterHeight;
			break;
		default:
			return mFont->getGlyphAspectRatio(ucp) * mCharacterHeight;
			break;
	}
}

void MovableText::WriteLogicial(const u32string &text)
{
	// TODO: Support RTL stuff.
	WriteLtrVisual(text);
}

bool isspace(char32_t ucp)
{
	switch (ucp)
	{
		case U' ':
		case U'\t':
		case U'\n':
		case U'\r':
			return true;
		default:
			return false;
	}
}

void MovableText::UpdateTextInfo()
{
	// TODO: Support RTL stuff.
	const auto &text = mTextUtf32;

	mLineCount = 1;
	mMaxWidth = 0;
	mNonspacesCount = 0;

	Ogre::Real currentWidth = 0;

	if (mMultiline)
	{
		for (auto ucp : text)
		{
			if (!isspace(ucp))
				++mNonspacesCount;

			if (ucp == U'\n')
			{
				mMaxWidth = max(mMaxWidth, currentWidth);
				currentWidth = 0;
				++mLineCount;
			}
			else
				currentWidth += GetCharacterWidthImpl(ucp);
		}
	}
	else
	{
		for (auto ucp : text)
		{
			if (!isspace(ucp) || (ucp == U'\n'))
				++mNonspacesCount;

			currentWidth += GetCharacterWidthImpl(ucp);
		}
	}

	mMaxWidth = max(mMaxWidth, currentWidth);

	Ogre::Real lineHeight = mCharacterHeight * mLineHeightRatio;
	mMaxHeight = mCharacterHeight + (mLineCount - 1)*lineHeight;
}

void MovableText::WriteLtrVisual(const u32string &text)
{
	if (mRenderOp.vertexData)
	{
		delete mRenderOp.vertexData;
		mRenderOp.vertexData = 0;
	}

	mRenderOp.vertexData = new VertexData();

	mRenderOp.indexData = 0;
	mRenderOp.vertexData->vertexStart = 0;
	mRenderOp.operationType = RenderOperation::OT_TRIANGLE_LIST;
	mRenderOp.useIndexes = false;

	VertexDeclaration *decl = mRenderOp.vertexData->vertexDeclaration;
	VertexBufferBinding *bind = mRenderOp.vertexData->vertexBufferBinding;

	size_t offset = 0;
	decl->addElement(0, offset, VET_FLOAT3, VES_POSITION);
	offset += VertexElement::getTypeSize(VET_FLOAT3);
	decl->addElement(0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0);
	offset += VertexElement::getTypeSize(VET_FLOAT2);
	decl->addElement(0, offset, Ogre::VET_FLOAT4, Ogre::VES_DIFFUSE);

	Ogre::Real left = (-0.5 - mAlignment.x/2) * mMaxWidth;
	Ogre::Real top = (0.5 - mAlignment.y/2) * mMaxHeight;

	setBoundingBox(AxisAlignedBox(Vector3(left, top - mMaxHeight, 0), Vector3(left + mMaxWidth, top, 0)));

	if (mNonspacesCount > 0)
	{
		mRenderOp.vertexData->vertexCount = mNonspacesCount * (mDoubleSided ? 12 : 6);

		HardwareVertexBufferSharedPtr buffer =
			HardwareBufferManager::getSingleton().createVertexBuffer
			(
				decl->getVertexSize(0),
				mRenderOp.vertexData->vertexCount,
				HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY
			);
		bind->setBinding(0, buffer);

		void *buf = static_cast<void*>(buffer->lock(HardwareBuffer::HBL_DISCARD));

		Ogre::Real lineHeight = mCharacterHeight * mLineHeightRatio;

		size_t lineStart = 0;
		Ogre::Real lineTop = top;

		if (mMultiline)
		{
			for (size_t line = 0; line < mLineCount; ++line)
			{
				Ogre::Real lineWidth = 0;
				size_t lineLength = 0;

				for (size_t i = lineStart; i < text.length(); ++i)
				{
					auto ucp = text[i];

					if (ucp == U'\n')
						break;
					else
					{
						lineWidth += GetCharacterWidthImpl(ucp);
						++lineLength;
					}
				}

				Ogre::Vector3 lineLeft = Vector3((-0.5 - mAlignment.x/2) * lineWidth, lineTop, 0);

				WriteLtrVisualLine(u32string_view(text.data() + lineStart, lineLength), buf, lineLeft);

				// Add length and length of '\n'.
				lineStart += lineLength + 1;
				lineTop -= lineHeight;
			}
		}
		else
		{
			Ogre::Real lineWidth = 0;

			for (size_t i = lineStart; i < text.length(); ++i)
				lineWidth += GetCharacterWidthImpl(text[i]);

			Ogre::Vector3 lineLeft = Vector3((-0.5 - mAlignment.x/2) * lineWidth, lineTop, 0);

			WriteLtrVisualLine(u32string_view(text.data()), buf, lineLeft);
		}

		buffer->unlock();
	}

	mNeedsUpdate = false;
}

template <typename T>
inline T *&Ve(void *&buf)
{
	return (T*&)(buf);
}

void MovableText::WriteLtrVisualLine(const u32string_view &text, void *&buf, Vector3 left)
{
	for (auto ucp : text)
	{
		Ogre::Real charWidth = GetCharacterWidthImpl(ucp);

		if (!isspace(ucp) || ucp == U'\n')
		{
			auto uvr = mFont->getGlyphTexCoords(ucp);
			const auto &u0 = uvr.left;
			const auto &u1 = uvr.right;
			const auto &v0 = uvr.top;
			const auto &v1 = uvr.bottom;

			// Left Top Triangle, Left Top Corner
			*Ve<float>(buf)++ = left.x;
			*Ve<float>(buf)++ = left.y;
			*Ve<float>(buf)++ = left.z;
			*Ve<float>(buf)++ = u0;
			*Ve<float>(buf)++ = v0;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			// Left Top Triangle, Left Bottom Corner
			*Ve<float>(buf)++ = left.x;
			*Ve<float>(buf)++ = left.y - mCharacterHeight;
			*Ve<float>(buf)++ = left.z;
			*Ve<float>(buf)++ = u0;
			*Ve<float>(buf)++ = v1;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			// Left Top Triangle, Right Top Corner
			*Ve<float>(buf)++ = left.x + charWidth;
			*Ve<float>(buf)++ = left.y;
			*Ve<float>(buf)++ = left.z;
			*Ve<float>(buf)++ = u1;
			*Ve<float>(buf)++ = v0;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			// Right Bottom Triangle, Left Bottom Corner
			*Ve<float>(buf)++ = left.x;
			*Ve<float>(buf)++ = left.y - mCharacterHeight;
			*Ve<float>(buf)++ = left.z;
			*Ve<float>(buf)++ = u0;
			*Ve<float>(buf)++ = v1;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			// Right Bottom Triangle, Right Bottom Corner
			*Ve<float>(buf)++ = left.x + charWidth;
			*Ve<float>(buf)++ = left.y - mCharacterHeight;
			*Ve<float>(buf)++ = left.z;
			*Ve<float>(buf)++ = u1;
			*Ve<float>(buf)++ = v1;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			// Right Bottom Triangle, Right Top Corner
			*Ve<float>(buf)++ = left.x + charWidth;
			*Ve<float>(buf)++ = left.y;
			*Ve<float>(buf)++ = left.z;
			*Ve<float>(buf)++ = u1;
			*Ve<float>(buf)++ = v0;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			if (mDoubleSided)
			{
				// Left Top Triangle, Left Top Corner
				*Ve<float>(buf)++ = left.x;
				*Ve<float>(buf)++ = left.y;
				*Ve<float>(buf)++ = left.z;
				*Ve<float>(buf)++ = u0;
				*Ve<float>(buf)++ = v0;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;

				// Left Top Triangle, Right Top Corner
				*Ve<float>(buf)++ = left.x + charWidth;
				*Ve<float>(buf)++ = left.y;
				*Ve<float>(buf)++ = left.z;
				*Ve<float>(buf)++ = u1;
				*Ve<float>(buf)++ = v0;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;

				// Left Top Triangle, Left Bottom Corner
				*Ve<float>(buf)++ = left.x;
				*Ve<float>(buf)++ = left.y - mCharacterHeight;
				*Ve<float>(buf)++ = left.z;
				*Ve<float>(buf)++ = u0;
				*Ve<float>(buf)++ = v1;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;

				// Right Bottom Triangle, Left Bottom Corner
				*Ve<float>(buf)++ = left.x;
				*Ve<float>(buf)++ = left.y - mCharacterHeight;
				*Ve<float>(buf)++ = left.z;
				*Ve<float>(buf)++ = u0;
				*Ve<float>(buf)++ = v1;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;

				// Right Bottom Triangle, Right Top Corner
				*Ve<float>(buf)++ = left.x + charWidth;
				*Ve<float>(buf)++ = left.y;
				*Ve<float>(buf)++ = left.z;
				*Ve<float>(buf)++ = u1;
				*Ve<float>(buf)++ = v0;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;

				// Right Bottom Triangle, Right Bottom Corner
				*Ve<float>(buf)++ = left.x + charWidth;
				*Ve<float>(buf)++ = left.y - mCharacterHeight;
				*Ve<float>(buf)++ = left.z;
				*Ve<float>(buf)++ = u1;
				*Ve<float>(buf)++ = v1;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;
			}
		}

		left.x += charWidth;
	}
}
