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

#include "FontTextRun.hpp"

#include <unordered_map>
#include <Kros/Utils/Hash/hasher.hpp>

#include <boost/qvm/swizzle.hpp>
#include <harfbuzz/hb.h>

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Scenes/Fonts/detail/FontImpl.hpp"
#include "Kros/XrUi/Scenes/Meshes/Topologies/VertexIndex.hpp"

#include "detail/GlyphMapMaterial.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Text2d;
using namespace Kros::XrUi::Scenes::Text2d::detail;

namespace
{
	template <typename T, typename... Args>
	class shared_cache_impl :
		public std::enable_shared_from_this<shared_cache_impl<T, Args...>>
	{
		public:
			template <typename... A>
			std::shared_ptr<const T> make(A &&... args);
		private:
			// TODO: Return to using weak_ptr, but keep some GlyphMaps around longer?
			std::unordered_map<std::tuple<Args...>, std::shared_ptr<const T>, hasher<std::tuple<Args...>>> mObjects;
	};

	template <typename T, typename... Args>
	template <typename... A>
	std::shared_ptr<const T> shared_cache_impl<T, Args...>::make(A &&... args)
	{
		std::tuple<Args...> key = { args... };

		if (mObjects.count(key))
			return mObjects.at(std::move(key));
		else
		{
			auto thisPtr = std::enable_shared_from_this<shared_cache_impl<T, Args...>>::shared_from_this();

			auto valuePtr =
				std::shared_ptr<const T>
				(
					new T(std::forward<A>(args)...),
					[thisPtr { std::move(thisPtr) }, key](auto ptr)
					{
						const auto t = thisPtr;

						delete ptr;
						t->mObjects.erase(key);
					}
				);

			mObjects.emplace(std::move(key), valuePtr);
			return valuePtr;
		}
	}

	template <typename T, typename... Args>
	class shared_cache
	{
		public:
			shared_cache();

			template <typename... A>
			std::shared_ptr<const T> make(A &&... args);
		private:
			std::shared_ptr<shared_cache_impl<T, Args...>> mImpl;
	};

	template <typename T, typename... Args>
	inline shared_cache<T, Args...>::shared_cache() :
		mImpl(make_shared<shared_cache_impl<T, Args...>>())
	{
	}

	template <typename T, typename... Args>
	template <typename... A>
	inline std::shared_ptr<const T> shared_cache<T, Args...>::make(A &&... args)
	{
		return mImpl->make(std::forward<A>(args)...);
	}

	shared_cache<GlyphMap, FontRasterization, pair<uint32_t, uint32_t>>& GetGlyphMapsCache()
	{
		static shared_cache<GlyphMap, FontRasterization, pair<uint32_t, uint32_t>> mCache;

		return mCache;
	}
}

namespace
{
	//constexpr const auto PixelDensity = 2*96*dpi;
	constexpr const auto PixelDensity = 96*dpi;

	//constexpr size_t GlyphRangeSize = 0x100;
	constexpr size_t GlyphRangeSize = 0x80;

	size_t GetGlyphRangeIndex(uint32_t glyphIndex)
	{
		return glyphIndex / GlyphRangeSize;
	}

	pair<size_t, size_t> GetGlyphRangeFromGlyphRangeIndex(size_t glyphRangeIndex)
	{
		return { glyphRangeIndex * GlyphRangeSize, (glyphRangeIndex + 1) * GlyphRangeSize };
	}
}

FontTextRun::FontTextRun(Font font, Colora color) :
	MovableEntity("Font Text Run"),
	mFontRasterization(move(font).GetRasterization(PixelDensity)),
	mColor(color),
	mScale({ 1.0 * si::meters, 1.0 * si::meters }),
	mThickness(0, 0, 0, 0),
	mMesh(Renderer::GetInstance()->MakeDynamicMesh())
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
	const auto font = mFontRasterization.GetFont();

	mCaretPositions.clear();
	mMeshInstance = nullptr;

	hb_buffer_t* buffer = hb_buffer_create();

	// TODO: Unclear if HarfBuzz documentation means "codeunits" instead of "characters".
	size_t b = (const char*)(begin) - (const char*)(body.begin());
	size_t l = (const char*)(end) - begin;
	hb_buffer_add_utf8(buffer, body.data(), body.length(segment_type::CodeUnit), b, l);

	// TODO: Use a BiDi algorithm and split into multiple runs to support RTL text.
	hb_buffer_set_direction(buffer, HB_DIRECTION_LTR);
	
	hb_shape(font.mImpl->Harfbuzz, buffer, nullptr, 0);

	uint32_t glyphCount;
	hb_glyph_info_t* glyphInfos = hb_buffer_get_glyph_infos(buffer, &glyphCount);
	hb_glyph_position_t* glyphPositions = hb_buffer_get_glyph_positions(buffer, &glyphCount);

	map<size_t, uint32_t> glyphCountsByGlyphRangeIndex;
	map<size_t, MaterialHandle> materialsByGlyphRangeIndex;

	for (uint32_t i = 0; i < glyphCount; ++i)
	{
		const auto glyphRangeIndex = GetGlyphRangeIndex(glyphInfos[i].codepoint);

		if (glyphCountsByGlyphRangeIndex.count(glyphRangeIndex))
			glyphCountsByGlyphRangeIndex.at(glyphRangeIndex) += 1;
		else
			glyphCountsByGlyphRangeIndex.emplace(glyphRangeIndex, 1);
	}

	map<size_t, size_t> submeshIndexesByGlyphRangeIndex;
	vector<shared_ptr<const GlyphMap>> glyphMapsBySubmeshIndex;
	vector<MaterialHandle> materialsBySubmeshIndex;
	vector<StructBuffer> vertexBuffersBySubmeshIndex;
	vector<StructBuffer> pointBuffersBySubmeshIndex;

	vertexBuffersBySubmeshIndex.reserve(glyphCountsByGlyphRangeIndex.size());
	pointBuffersBySubmeshIndex.reserve(glyphCountsByGlyphRangeIndex.size());

	for (const auto& glyphCountByGlyphRangeIndex : glyphCountsByGlyphRangeIndex)
	{
		size_t glyphRangeIndex = glyphCountByGlyphRangeIndex.first;
		size_t i = submeshIndexesByGlyphRangeIndex.size();

		submeshIndexesByGlyphRangeIndex.emplace(glyphRangeIndex, i);

		shared_ptr<const GlyphMap> glyphMap =
			GetGlyphMapsCache().make(mFontRasterization, GetGlyphRangeFromGlyphRangeIndex(glyphRangeIndex));

		glyphMapsBySubmeshIndex.push_back(glyphMap);

		// TODO: Clean out unused materials from materials cache.
		if (!mMaterialsByGlyphRangeIndex.count(glyphRangeIndex))
		{
			mMaterialsByGlyphRangeIndex.emplace
			(
				glyphRangeIndex,
				Renderer::GetInstance()->MakeMaterial(GlyphMapMaterial(move(glyphMap), mColor, CompositionState::Transparent))
			);
		}

		materialsBySubmeshIndex.push_back(mMaterialsByGlyphRangeIndex.at(glyphRangeIndex));

		vertexBuffersBySubmeshIndex.emplace_back(ElementTraits<Vertex>::GetFormat(), 4 * glyphCount);
		pointBuffersBySubmeshIndex.emplace_back(ElementTraits<VertexIndex32>::GetFormat(), 2 * 3 * glyphCount);
	}

	const auto beginCharIndex = begin.get_character_index();

	mCaretPositions.reserve(end.get_character_index() - beginCharIndex);

	const auto fontMaxBoundingBox = font.GetMaxBoundingBox();

	double next = 0;
	mCaretPositions.emplace_back(next);

	// TODO: Allow vertical text layout.
	mThickness.Top = fontMaxBoundingBox.Top / si::meters;
	mThickness.Bottom = fontMaxBoundingBox.Bottom / si::meters;

	pair<double, double> primaryBounds = { 0, 0 };

	size_t charIndex = 0;
	auto previousCharIter = begin;
	auto nextCharIter = previousCharIter.offset(segment_type::Character, 1);

	for (uint32_t i = 0; i < glyphCount; ++i)
	{
		const auto glyphIndex = glyphInfos[i].codepoint;

		const auto glyph = font.GetGlyph(glyphIndex);
		const auto firstVertexIndex = 4 * i;
		const auto firstPointIndex = 2 * 3 * i;

		const vec<double, 2> glyphSize = glyph.GetSize() / si::meters;
		
		vec<int, 2> harfbuzzUnitsPerEm;
		hb_font_get_scale(font.mImpl->Harfbuzz, &X(harfbuzzUnitsPerEm), &Y(harfbuzzUnitsPerEm));
		const vec<double, 2> harfbuzzUnitDensity = harfbuzzUnitsPerEm / (font.GetSize() / si::meters);
		//const double internalUnitDensity = font.GetInternalUnitDensity() * si::meters;

		// TODO: Allow vertical text layout.
		vec<double, 2> offset =
			{
				glyphPositions[i].x_offset / X(harfbuzzUnitDensity),
				glyphPositions[i].y_offset / Y(harfbuzzUnitDensity)
			};
		offset += glyph.GetBearingForHorizontal() / si::meters;

		// TODO: Allow vertical text layout.
		const vec<double, 2> pos = vec<double, 2> { next, 0 } + offset;

		// TODO: Allow vertical text layout.
		primaryBounds.first = min(primaryBounds.first, X(pos));
		primaryBounds.first = min(primaryBounds.first, X(pos) + X(glyphSize));
		primaryBounds.second = max(primaryBounds.second, X(pos));
		primaryBounds.second = max(primaryBounds.second, X(pos) + X(glyphSize));

		const auto submeshIndex = submeshIndexesByGlyphRangeIndex.at(GetGlyphRangeIndex(glyphIndex));
		const auto glyphBox = glyphMapsBySubmeshIndex.at(submeshIndex)->GetGlyph(glyphIndex);

		const auto vertexBufferView = vertexBuffersBySubmeshIndex.at(submeshIndex).GetView<Vertex>();
		vertexBufferView[firstVertexIndex + 0] = { XY0(pos), { float(glyphBox.Left), float(glyphBox.Bottom) } };
		vertexBufferView[firstVertexIndex + 1] = { XY0(pos) + _0Y0(glyphSize), { float(glyphBox.Left), float(glyphBox.Top) } };
		vertexBufferView[firstVertexIndex + 2] = { XY0(pos) + XY0(glyphSize), { float(glyphBox.Right), float(glyphBox.Top) } };
		vertexBufferView[firstVertexIndex + 3] = { XY0(pos) + X00(glyphSize), { float(glyphBox.Right), float(glyphBox.Bottom) } };

		const auto pointBufferView = pointBuffersBySubmeshIndex.at(submeshIndex).GetView<VertexIndex32>();
		pointBufferView[firstPointIndex + 0 + 0] = firstVertexIndex + 0;
		pointBufferView[firstPointIndex + 0 + 1] = firstVertexIndex + 1;
		pointBufferView[firstPointIndex + 0 + 2] = firstVertexIndex + 2;
		pointBufferView[firstPointIndex + 3 + 0] = firstVertexIndex + 2;
		pointBufferView[firstPointIndex + 3 + 1] = firstVertexIndex + 3;
		pointBufferView[firstPointIndex + 3 + 2] = firstVertexIndex + 0;

		// TODO: Allow vertical text layout.
		// TODO: Allow RTL.
		const auto advance = glyphPositions[i].x_advance / X(harfbuzzUnitDensity);

		// TODO: Allow RTL.
		// TODO: Make sure combining glyphs are handled correctly.
		next += advance;

		while (nextCharIter.get_codeunit_index() <= glyphInfos[i].cluster)
		{
			++charIndex;
			previousCharIter = nextCharIter;
			nextCharIter.offset(segment_type::Character, 1);
		}

		if (charIndex + 1 < mCaretPositions.size())
			mCaretPositions[charIndex + 1] = max(mCaretPositions[charIndex + 1], next);
		else
		{
			size_t oldCharCount = mCaretPositions.size() - 1;
			size_t addedCharCount = charIndex + 1 - oldCharCount;

			for (size_t c = oldCharCount; c < oldCharCount + addedCharCount; ++c)
			{
				const auto prev = mCaretPositions.at(c);
				mCaretPositions.push_back(prev + advance/addedCharCount);
			}
		}
	}

	// TODO: Allow vertical text layout.
	primaryBounds.first = min(primaryBounds.first, next);
	primaryBounds.second = max(primaryBounds.second, next);

	mThickness.Left = primaryBounds.first - 0;
	mThickness.Right = primaryBounds.second - next;

	Mesh mesh;

	for (size_t submeshIndex = 0; submeshIndex < submeshIndexesByGlyphRangeIndex.size(); ++submeshIndex)
	{
		mesh.Submeshes.emplace_back
		(
			materialsBySubmeshIndex.at(submeshIndex),
			Renderer::GetInstance()->MakeTopology(TriangleList(move(pointBuffersBySubmeshIndex.at(submeshIndex)))),
			Renderer::GetInstance()->MakeVertexBuffer(move(vertexBuffersBySubmeshIndex.at(submeshIndex)))
		);
	}
	
	// TODO: Allow mesh instances to adapt to dyanamic meshes?

	mMesh.Set(move(mesh));
	mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(mMesh));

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
	// TODO: This is the problem.
	return mCaretPositions.at(mCaretPositions.size() - 1) - mCaretPositions.at(0);
}
