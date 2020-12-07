#ifndef Unicorn_Xr_Styling_Groups_BoxingStyle_hpp
#define Unicorn_Xr_Styling_Groups_BoxingStyle_hpp

#include <optional>
#include <Unicorn/Utils/Hash/hash.hpp>

#include "../BoxThicknessSpec.hpp"
#include "../BoxFrameVisibilitySpec.hpp"
#include "../MaterialSpec.hpp"
#include "../PhongMaterial.hpp"

namespace Unicorn::Xr::Styling
{
	class ColorStyle;
	class ModelStyle;
	class Flow;
	class FlowStyleSpec;

	struct BoxingStyle
	{
		//! \brief The spacing between frame border and surroundings.
		Geometry::BoxThickness Margin;

		//! \brief The spacing between Widget border and frame border.
		Geometry::BoxThickness Padding;

		// TODO: Rename Frame to Border
		Utils::poly_any<Material> FrameMaterial;
		bool FrameIsVisible;
		// TODO: other Frame stuff

		BoxingStyle();

		BoxingStyle
		(
			const Geometry::BoxThickness &margin, const Geometry::BoxThickness &padding,
			Utils::poly_any<Material> frameMaterial, bool frameIsVisible
		);

		bool operator ==(const BoxingStyle &rhs) const;
		bool operator !=(const BoxingStyle &rhs) const;

		size_t hash_code() const;
	};

	inline BoxingStyle::BoxingStyle() :
		FrameMaterial(PhongMaterial({ 0.5, 0.5, 0.5, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }, { 0.25, 0.25, 0.25, 1.0 })),
		FrameIsVisible(false)
	{
	}

	inline BoxingStyle::BoxingStyle
	(
		const Geometry::BoxThickness &margin, const Geometry::BoxThickness &padding, Utils::poly_any<Material> frameMaterial, bool frameIsVisible
	) :
		Margin(margin),
		Padding(padding),
		FrameMaterial(std::move(frameMaterial)),
		FrameIsVisible(frameIsVisible)
	{
	}

	inline bool BoxingStyle::operator ==(const BoxingStyle &rhs) const
	{
		return
			Margin == rhs.Margin and
			Padding == rhs.Padding and
			FrameMaterial == rhs.FrameMaterial and
			FrameIsVisible == rhs.FrameIsVisible;
	}

	inline bool BoxingStyle::operator !=(const BoxingStyle &rhs) const
	{
		return
			Margin != rhs.Margin or
			Padding != rhs.Padding or
			FrameMaterial != rhs.FrameMaterial or
			FrameIsVisible != rhs.FrameIsVisible;
	}

	inline size_t BoxingStyle::hash_code() const
	{
		return Utils::combined_hash(Margin, Padding, FrameMaterial, FrameIsVisible);
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Xr::Styling::BoxingStyle>
	{
		inline size_t operator ()(const Unicorn::Xr::Styling::BoxingStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
