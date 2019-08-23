#include "MovableText.hpp"

#include <OgreFontManager.h>
#include <OgreHardwareBufferManager.h>
#include <OgreMaterialManager.h>
#include <OgreNode.h>
#include <OgreRoot.h>
#include <OgreTechnique.h>

#include "Text/GlyphPlacement.hpp"
#include "Fonts/FontFaceCollection.hpp"

using namespace std;
using namespace Ogre;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Fonts;
using namespace Unicorn::Xr::detail::Text;

MovableText::MovableText() :
	mNeedsUpdate(false),
	mCharacterHeight(),
	mLineHeightRatio(),
	mColour(),
	mDoubleSided(true),
	mMultiline(true),
	mLineCount(0),
	mMaxWidth(0),
	mMaxHeight(0)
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
		leftOffset += mGlyphSet.GetGlyphByCodepoint(lineText[i]).Size.x;

	Ogre::Real lineWidth = leftOffset;

	for (size_t i = lineChar; i < lineText.size(); ++i)
		lineWidth += mGlyphSet.GetGlyphByCodepoint(lineText[i]).Size.x;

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
			for (size_t i = lineStart; i < mText.length(segment_type::CodeUnit); ++i)
			{
				const auto ucp = mText[i];

				if (ucp == U'\n')
					break;
				else
				{
					lineWidth += mGlyphSet.GetGlyphByCodepoint(ucp).Size.x;
					++lineLength;
				}
			}
		}
		else
		{
			for (size_t i = lineStart; i < mText.length(segment_type::CodeUnit); ++i)
			{
				const auto ucp = mText[i];

				lineWidth += mGlyphSet.GetGlyphByCodepoint(ucp).Size.x;
				++lineLength;
			}
		}

		if (lineTop - mCharacterHeight - (mCharacterHeight * (mLineHeightRatio - 1))/2 < position.y || line == mLineCount - 1)
		{
			Ogre::Vector3 lineLeft = Vector3((-0.5 - mAlignment.x/2) * lineWidth, lineTop, 0);
			const auto lineText = u32string_view(mText.data() + lineStart, lineLength);

			for (size_t lineChar = 0; lineChar < lineText.size(); ++lineChar)
			{
				const auto current = lineText[lineChar];

				Ogre::Real charWidth = mGlyphSet.GetGlyphByCodepoint(current).Size.x;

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

void MovableText::SetFontAndMaterial(const FontPtr &font, const MaterialPtr &material)
{
	mFont = font;
	mGlyphSet.SetFont(mFont);
	mMaterial = material;

	mNeedsUpdate = true;

	UpdateShapedText();

	if (!mRenderOp.vertexData)
		Draw();
}

void MovableText::SetCharacterHeight(Real characterHeight)
{
	mCharacterHeight = characterHeight;
	mGlyphSet.SetCharacterHeight(characterHeight);

	mNeedsUpdate = true;

	// HACK: This fixes a bug with text being out of alignment when character height changes, but this may be excessive.
	if (mFont)
	{
		UpdateShapedText();

		if (!mRenderOp.vertexData)
			Draw();
	}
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
	mText = textUtf32;
	mNeedsUpdate = true;

	if (mFont)
	{
		UpdateShapedText();

		if (!mRenderOp.vertexData)
			Draw();
	}
}

void MovableText::SetText(std::u32string &&textUtf32)
{
	mText = move(textUtf32);
	mNeedsUpdate = true;

	if (mFont)
	{
		UpdateShapedText();

		if (!mRenderOp.vertexData)
			Draw();
	}
}

void MovableText::getRenderOperation(Ogre::RenderOperation& op)
{
	if (mNeedsUpdate)
		Draw();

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

void MovableText::UpdateShapedText()
{
	mShapedTextLines.clear();

	if (mMultiline)
	{
		const auto textEnd = mText.end();

		mLineCount = textEnd.get_line_index() + 1;

		for (auto lineStart = mText.begin(); lineStart < textEnd; lineStart.offset(segment_type::Line))
		{
			auto lineEnd = lineStart;
			lineEnd.offset(segment_type::Line);
			auto &shapedLine = mShapedTextLines.emplace_back(lineStart, lineEnd);

			for (auto cpPosition = lineStart; cpPosition < lineEnd; cpPosition.offset(segment_type::CodePoint))
			{
				// Don't append a glyph for new line codepoints when in multiline mode.
				if (cpPosition.get_codepoint() != U'\n')
				{
					const auto &glyph = mGlyphSet.GetGlyphByCodepoint(cpPosition.get_codepoint());

					shapedLine.AppendGlyph
					(
						cpPosition,
						glyph,
						{ 0.0, 0.0 },
						{ glyph.Size.x, 0.0 }
					);
				}
			}
		}
	}
	else
	{
		mLineCount = 1;
		ShapeTextLine(mShapedTextLines.emplace_back(mText.begin(), mText.end()));
	}

	mMaxWidth = 0;

	for (const auto shapedLine : mShapedTextLines)
		mMaxWidth = max(mMaxWidth, shapedLine.GetRectangle().width());

	Ogre::Real lineHeight = mCharacterHeight * mLineHeightRatio;
	mMaxHeight = mCharacterHeight + (mLineCount - 1)*lineHeight;
}

void MovableText::ShapeTextLine(detail::Text::ShapedTextRun &shapedTextLine)
{
	const auto &textRange = shapedTextLine.GetTextRange();

	for (auto cpPosition = textRange.first; cpPosition < textRange.second; cpPosition.offset(segment_type::CodePoint))
	{
		// Don't append a glyph for new line codepoints when in multiline mode.
		if (!((cpPosition.get_codepoint() == U'\n') and mMultiline))
		{
			const auto &glyph = mGlyphSet.GetGlyphByCodepoint(cpPosition.get_codepoint());

			shapedTextLine.AppendGlyph
			(
				cpPosition,
				glyph,
				{ 0.0, 0.0 },
				{ glyph.Size.x, 0.0 }
			);
		}
	}
}

void MovableText::Draw()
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

	size_t visibleGlyphCount = 0;

	for (const auto &shapedLine : mShapedTextLines)
		visibleGlyphCount += shapedLine.GetVisibleGlyphCount();

	if (visibleGlyphCount > 0)
	{
		// TODO: Count visible glyphs.
		mRenderOp.vertexData->vertexCount = visibleGlyphCount * (mDoubleSided ? 12 : 6);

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
		Ogre::Real lineTop = top;

		for (size_t lineIndex = 0; lineIndex < mShapedTextLines.size(); ++lineIndex)
		{
			const auto &shapedLine = mShapedTextLines[lineIndex];
			Ogre::Real lineWidth = shapedLine.GetRectangle().width();
			Ogre::Vector3 lineLeft = Vector3((-0.5 - mAlignment.x/2) * lineWidth, lineTop, 0);

			DrawShapedText(shapedLine, buf, lineLeft);

			lineTop -= lineHeight;
		}

		buffer->unlock();
	}

	mNeedsUpdate = false;
}

namespace
{
	template <typename T>
	inline T *&Ve(void *&buf)
	{
		return (T*&)(buf);
	}
}

void MovableText::DrawShapedText(const ShapedTextRun &shapedText, void *&buf, Vector3 left)
{
	for (const auto &glyphPlacement : shapedText.GetGlyphs())
	{
		const auto position = glyphPlacement.GetPosition();
		const auto offset = glyphPlacement.GetOffset();
		const Vector3 glyphLeft = left + Vector3(position.x + offset.x, position.y + offset.y, 0.0);

		const auto glyph = glyphPlacement.GetGlyph();

		if (glyph.GetIsVisible())
		{
			auto uvr =  glyph.TextureCoordinates;
			const auto &u0 = uvr.left;
			const auto &u1 = uvr.right;
			const auto &v0 = uvr.top;
			const auto &v1 = uvr.bottom;

			// Left Top Triangle, Left Top Corner
			*Ve<float>(buf)++ = glyphLeft.x;
			*Ve<float>(buf)++ = glyphLeft.y;
			*Ve<float>(buf)++ = glyphLeft.z;
			*Ve<float>(buf)++ = u0;
			*Ve<float>(buf)++ = v0;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			// Left Top Triangle, Left Bottom Corner
			*Ve<float>(buf)++ = glyphLeft.x;
			*Ve<float>(buf)++ = glyphLeft.y - glyph.Size.y;
			*Ve<float>(buf)++ = glyphLeft.z;
			*Ve<float>(buf)++ = u0;
			*Ve<float>(buf)++ = v1;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			// Left Top Triangle, Right Top Corner
			*Ve<float>(buf)++ = glyphLeft.x + glyph.Size.x;
			*Ve<float>(buf)++ = glyphLeft.y;
			*Ve<float>(buf)++ = glyphLeft.z;
			*Ve<float>(buf)++ = u1;
			*Ve<float>(buf)++ = v0;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			// Right Bottom Triangle, Left Bottom Corner
			*Ve<float>(buf)++ = glyphLeft.x;
			*Ve<float>(buf)++ = glyphLeft.y - glyph.Size.y;
			*Ve<float>(buf)++ = glyphLeft.z;
			*Ve<float>(buf)++ = u0;
			*Ve<float>(buf)++ = v1;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			// Right Bottom Triangle, Right Bottom Corner
			*Ve<float>(buf)++ = glyphLeft.x + glyph.Size.x;
			*Ve<float>(buf)++ = glyphLeft.y - glyph.Size.y;
			*Ve<float>(buf)++ = glyphLeft.z;
			*Ve<float>(buf)++ = u1;
			*Ve<float>(buf)++ = v1;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			// Right Bottom Triangle, Right Top Corner
			*Ve<float>(buf)++ = glyphLeft.x + glyph.Size.x;
			*Ve<float>(buf)++ = glyphLeft.y;
			*Ve<float>(buf)++ = glyphLeft.z;
			*Ve<float>(buf)++ = u1;
			*Ve<float>(buf)++ = v0;
			*Ve<float>(buf)++ = mColour.r;
			*Ve<float>(buf)++ = mColour.g;
			*Ve<float>(buf)++ = mColour.b;
			*Ve<float>(buf)++ = mColour.a;

			if (mDoubleSided)
			{
				// Left Top Triangle, Left Top Corner
				*Ve<float>(buf)++ = glyphLeft.x;
				*Ve<float>(buf)++ = glyphLeft.y;
				*Ve<float>(buf)++ = glyphLeft.z;
				*Ve<float>(buf)++ = u0;
				*Ve<float>(buf)++ = v0;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;

				// Left Top Triangle, Right Top Corner
				*Ve<float>(buf)++ = glyphLeft.x + glyph.Size.x;
				*Ve<float>(buf)++ = glyphLeft.y;
				*Ve<float>(buf)++ = glyphLeft.z;
				*Ve<float>(buf)++ = u1;
				*Ve<float>(buf)++ = v0;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;

				// Left Top Triangle, Left Bottom Corner
				*Ve<float>(buf)++ = glyphLeft.x;
				*Ve<float>(buf)++ = glyphLeft.y - glyph.Size.y;
				*Ve<float>(buf)++ = glyphLeft.z;
				*Ve<float>(buf)++ = u0;
				*Ve<float>(buf)++ = v1;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;

				// Right Bottom Triangle, Left Bottom Corner
				*Ve<float>(buf)++ = glyphLeft.x;
				*Ve<float>(buf)++ = glyphLeft.y - glyph.Size.y;
				*Ve<float>(buf)++ = glyphLeft.z;
				*Ve<float>(buf)++ = u0;
				*Ve<float>(buf)++ = v1;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;

				// Right Bottom Triangle, Right Top Corner
				*Ve<float>(buf)++ = glyphLeft.x + glyph.Size.x;
				*Ve<float>(buf)++ = glyphLeft.y;
				*Ve<float>(buf)++ = glyphLeft.z;
				*Ve<float>(buf)++ = u1;
				*Ve<float>(buf)++ = v0;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;

				// Right Bottom Triangle, Right Bottom Corner
				*Ve<float>(buf)++ = glyphLeft.x + glyph.Size.x;
				*Ve<float>(buf)++ = glyphLeft.y - glyph.Size.y;
				*Ve<float>(buf)++ = glyphLeft.z;
				*Ve<float>(buf)++ = u1;
				*Ve<float>(buf)++ = v1;
				*Ve<float>(buf)++ = mColour.r;
				*Ve<float>(buf)++ = mColour.g;
				*Ve<float>(buf)++ = mColour.b;
				*Ve<float>(buf)++ = mColour.a;
			}
		}
	}
}
