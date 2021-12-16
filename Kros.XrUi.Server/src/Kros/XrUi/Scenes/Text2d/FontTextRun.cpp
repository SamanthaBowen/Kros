#include "FontTextRun.hpp"

#include <boost/qvm/swizzle.hpp>
#include <harfbuzz/hb.h>

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Scenes/Fonts/detail/FontImpl.hpp"
#include "Kros/XrUi/Scenes/Meshes/Topologies/VertexIndex.hpp"

#include "Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Text2d;

namespace
{
	// TODO: Move these to reference.
	constexpr auto milli = 0.001;
	constexpr auto inch = 25.4 * milli * si::meters;	// The international inch, according to Wikipedia.
	constexpr const auto dpi = 1.0/inch;

	//constexpr const auto PixelDensity = 2*96*dpi;
	constexpr const auto PixelDensity = 96*dpi;
}

FontTextRun::FontTextRun(Font font, Colora color) :
	MovableEntity("Font Text Run"),
	mFont(move(font)),
	mGlyphMap(make_shared<GlyphMap>(mFont.GetRasterization(PixelDensity), pair<uint32_t, uint32_t> {0x00, 0xFF})),
	mGlyphMaterial(mGlyphMap, color, CompositionState::Transparent),
	mScale({ 1.0 * si::meters, 1.0 * si::meters }),
	mThickness(0, 0, 0, 0)
	//mMesh(Renderer::GetInstance()->MakeDynamicMesh())
{
}

FontTextRun::~FontTextRun()
{
}

namespace
{
	struct Vertex
	{
		vec<float, 3> Position;
		vec<float, 2> TexturePoint;
	};
}

template <>
class StructTraits<Vertex>
{
	public:
		inline static const array<StructFormatField, 2> Fields
		{
			StructFormatField(Attribute::Position, &Vertex::Position),
			StructFormatField(Attribute::TexturePoint, &Vertex::TexturePoint)
		};
};

void FontTextRun::SetText
(
	utf8_view body,
	utf8_view::text_iterator begin,
	utf8_view::text_iterator end
)
{
	mCaretPositions.clear();
	mMeshInstance = nullptr;

	hb_buffer_t* buffer = hb_buffer_create();

	// TODO: Unclear if HarfBuzz documentation means "codeunits" instead of "characters".
	size_t b = (const char*)(begin) - (const char*)(body.begin());
	size_t l = (const char*)(end) - begin;
	hb_buffer_add_utf8(buffer, body.data(), body.length(segment_type::CodeUnit), b, l);

	// TODO: Use a BiDi algorithm and split into multiple runs to support RTL text.
	hb_buffer_set_direction(buffer, HB_DIRECTION_LTR);
	
	hb_shape(mFont.mImpl->Harfbuzz, buffer, nullptr, 0);

	uint32_t glyphCount;
	hb_glyph_info_t* glyphInfos = hb_buffer_get_glyph_infos(buffer, &glyphCount);
	hb_glyph_position_t* glyphPositions = hb_buffer_get_glyph_positions(buffer, &glyphCount);

	StructBuffer vertexBuffer(ElementTraits<Vertex>::GetFormat(), 4 * glyphCount);
	StructBuffer pointBuffer(ElementTraits<VertexIndex32>::GetFormat(), 2 * 3 * glyphCount);

	// This is only an approximate, since some glyphs may only be combining glyphs.
	mCaretPositions.reserve(glyphCount);

	const auto vertexBufferView = vertexBuffer.GetView<Vertex>();
	const auto pointBufferView = pointBuffer.GetView<VertexIndex32>();

	for (auto& vertex : vertexBufferView)
		vertex = { { 0, 0, 0 }, { 0, 0 } };

	for (auto& point : pointBufferView)
		point = 0;

	vec<double, 2> next { 0, 0 };

	const auto fontMaxBoundingBox = mFont.GetMaxBoundingBox();

	// TODO: Allow vertical text layout.
	mCaretPositions.emplace_back(X(next));
	mThickness.Top = fontMaxBoundingBox.Top / si::meters;
	mThickness.Bottom = fontMaxBoundingBox.Bottom / si::meters;

	pair<double, double> primaryBounds = { 0, 0 };

	for (uint32_t i = 0; i < glyphCount; ++i)
	{
		const auto glyph = mFont.GetGlyph(glyphInfos[i].codepoint);
		const auto glyphBox = mGlyphMap->GetGlyph(glyphInfos[i].codepoint);
		const auto firstVertexIndex = 4 * i;
		const auto firstPointIndex = 2 * 3 * i;

		const vec<double, 2> glyphSize = glyph.GetSize() / si::meters;
		
		vec<int, 2> harfbuzzUnitsPerEm;
		hb_font_get_scale(mFont.mImpl->Harfbuzz, &X(harfbuzzUnitsPerEm), &Y(harfbuzzUnitsPerEm));
		const vec<double, 2> harfbuzzUnitDensity = harfbuzzUnitsPerEm / (mFont.GetSize() / si::meters);
		//const double internalUnitDensity = mFont.GetInternalUnitDensity() * si::meters;

		// TODO: Allow vertical text layout.
		vec<double, 2> offset =
			{
				glyphPositions[i].x_offset / X(harfbuzzUnitDensity),
				glyphPositions[i].y_offset / Y(harfbuzzUnitDensity)
			};
		offset += glyph.GetBearingForHorizontal() / si::meters;

		const vec<double, 2> pos = next + offset;

		// TODO: Allow vertical text layout.
		primaryBounds.first = min(primaryBounds.first, X(pos));
		primaryBounds.first = min(primaryBounds.first, X(pos) + X(glyphSize));
		primaryBounds.second = max(primaryBounds.second, X(pos));
		primaryBounds.second = max(primaryBounds.second, X(pos) + X(glyphSize));

		vertexBufferView[firstVertexIndex + 0] = { XY0(pos), { float(glyphBox.Left), float(glyphBox.Bottom) } };
		vertexBufferView[firstVertexIndex + 1] = { XY0(pos) + _0Y0(glyphSize), { float(glyphBox.Left), float(glyphBox.Top) } };
		vertexBufferView[firstVertexIndex + 2] = { XY0(pos) + XY0(glyphSize), { float(glyphBox.Right), float(glyphBox.Top) } };
		vertexBufferView[firstVertexIndex + 3] = { XY0(pos) + X00(glyphSize), { float(glyphBox.Right), float(glyphBox.Bottom) } };

		pointBufferView[firstPointIndex + 0 + 0] = firstVertexIndex + 0;
		pointBufferView[firstPointIndex + 0 + 1] = firstVertexIndex + 1;
		pointBufferView[firstPointIndex + 0 + 2] = firstVertexIndex + 2;

		pointBufferView[firstPointIndex + 3 + 0] = firstVertexIndex + 2;
		pointBufferView[firstPointIndex + 3 + 1] = firstVertexIndex + 3;
		pointBufferView[firstPointIndex + 3 + 2] = firstVertexIndex + 0;

		mCaretPositions.resize(glyphInfos[i].cluster + 1 + 1, mCaretPositions.at(glyphInfos[i].cluster));
		auto& caretPosition = mCaretPositions.at(glyphInfos[i].cluster + 1);

		// TODO: Allow vertical text layout.
		// TODO: Allow RTL.
		// TODO: Make sure combining glyphs are handled correctly.
		X(next) += glyphPositions[i].x_advance / X(harfbuzzUnitDensity);
		caretPosition = max(caretPosition, X(next));
		//X(next) += glyph.GetHorizontalAdvance() / si::meters;
	}

	// TODO: Allow vertical text layout.
	primaryBounds.first = min(primaryBounds.first, X(next));
	primaryBounds.second = max(primaryBounds.second, X(next));

	mThickness.Left = primaryBounds.first - 0;
	mThickness.Right = primaryBounds.second - X(next);

	Mesh mesh
	{
		{
			Submesh
			{
				mGlyphMaterial,
				Renderer::GetInstance()->MakeTopology(TriangleList(move(pointBuffer))),
				Renderer::GetInstance()->MakeVertexBuffer(move(vertexBuffer))
			}
		}
	};
	
	// TODO: Fix dyanamic meshes.

	auto meshHandle = Renderer::GetInstance()->MakeMesh(move(mesh));
	//mMesh.Set(move(mesh));

	mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(move(meshHandle)));
	//mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(mMesh));

	mMeshInstance->SetScale(XY0(mScale));

	hb_buffer_destroy(buffer);
}

vec<FontTextRun::Length, 2> FontTextRun::GetScale() const
{
	return mScale;
}

void FontTextRun::SetScale(vec<Length, 2> scale)
{
	mScale = scale;

	if (mMeshInstance)
		mMeshInstance->SetScale(XY0(mScale));
}

size_t FontTextRun::GetCaretRunCharCount() const
{
	return mCaretPositions.size() - 1;
}

vec<double, 2> FontTextRun::GetCaretPosition(size_t runCharIndex) const
{
	// TODO: Allow vertical text layout.
	return
		{
			mCaretPositions.at(runCharIndex),
			(mThickness.Top + mThickness.Bottom) / 2
		};
}

size_t FontTextRun::GetCaretRunCharIndex(vec<double, 2> position) const
{
	size_t index = 0;
	double minDistance = numeric_limits<double>::infinity();

	for (size_t i = 0; i < mCaretPositions.size(); ++i)
	{
		// TODO: Allow vertical text layout.
		const double distance = abs(mCaretPositions[i] - X(position));

		if (distance < minDistance)
		{
			index = i;
			minDistance = distance;
		}
		else
			return index;
	}

	return index;
}

BoxEdges2d<double> FontTextRun::GetThickness() const
{
	return mThickness;
}

double FontTextRun::GetBaselineLength()
{
	return mCaretPositions.at(mCaretPositions.size() - 1) - mCaretPositions.at(0);
}
