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
		/*!
			\brief The spacing between Widget border and frame border.
		*/
		BoxThickness Margin;

		BoxThickness Padding;

		// TODO: Rename Frame to Border
		Utils::poly_any<Material> FrameMaterial;
		bool FrameIsVisible;
		// TODO: other Frame stuff

		BoxingStyle();
		BoxingStyle(const BoxThickness &margin, const BoxThickness &padding, Utils::poly_any<Material> frameMaterial, bool frameIsVisible);

		bool operator ==(const BoxingStyle &rhs) const;
		bool operator !=(const BoxingStyle &rhs) const;

		size_t hash_code() const;
	};

	inline BoxingStyle::BoxingStyle() :
		FrameMaterial(PhongMaterial({ 0.5, 0.5, 0.5, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }, { 0.25, 0.25, 0.25, 1.0 })),
		FrameIsVisible(false)
	{
	}

	inline BoxingStyle::BoxingStyle(const BoxThickness &margin, const BoxThickness &padding, Utils::poly_any<Material> frameMaterial, bool frameIsVisible) :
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

	struct BoxingStyleSpec
	{
		BoxThicknessSpec Margin;
		BoxThicknessSpec Padding;
		MaterialSpec FrameMaterial;
		BoxFrameVisibilitySpec FrameIsVisible;
		// TODO: other Frame stuff
		
		BoxingStyleSpec() = default;
		BoxingStyleSpec(BoxThicknessSpec margin, BoxThicknessSpec padding);
		BoxingStyleSpec(BoxThicknessSpec margin, BoxThicknessSpec padding, MaterialSpec frameMaterial, BoxFrameVisibilitySpec frameIsVisible);
		BoxingStyleSpec(const BoxingStyle &other);
		BoxingStyleSpec(BoxingStyle &&other);
		
		explicit operator BoxingStyle() const;
		
		/* TODO: 
		bool operator ==(const BoxingStyleSpec &rhs) const;
		bool operator !=(const BoxingStyleSpec &rhs) const;
		*/
		
		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		bool GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model, const FlowStyleSpec &flows) const;
		BoxingStyleSpec Cascade(const BoxingStyleSpec &upper) const;
		
		BoxingStyle Compute
		(
			const ColorStyle &colors,
			const ModelStyle &model,
			const Flow &flow,
			std::optional<std::reference_wrapper<const BoxingStyle>> parent
		) const;
	};

	inline BoxingStyleSpec::BoxingStyleSpec(BoxThicknessSpec margin, BoxThicknessSpec padding) :
		Margin(margin),
		Padding(padding)
	{
	}
	
	inline BoxingStyleSpec::BoxingStyleSpec(BoxThicknessSpec margin, BoxThicknessSpec padding, MaterialSpec frameMaterial, BoxFrameVisibilitySpec frameIsVisible) :
		Margin(margin),
		Padding(padding),
		FrameMaterial(frameMaterial),
		FrameIsVisible(frameIsVisible)
	{
	}
	
	inline BoxingStyleSpec::BoxingStyleSpec(const BoxingStyle &other) :
		Margin(other.Margin),
		Padding(other.Padding),
		FrameMaterial(other.FrameMaterial),
		FrameIsVisible(other.FrameIsVisible)
	{
	}
	
	inline BoxingStyleSpec::BoxingStyleSpec(BoxingStyle &&other) :
		Margin(std::move(other.Margin)),
		Padding(std::move(other.Padding)),
		FrameMaterial(std::move(other.FrameMaterial)),
		FrameIsVisible(std::move(other.FrameIsVisible))
	{
	}
	
	inline BoxingStyleSpec::operator BoxingStyle() const
	{
		return
			BoxingStyle
			{
				BoxThickness(Margin), BoxThickness(Padding), (const Material &)(FrameMaterial), bool(FrameIsVisible)
			};
	}
	
	/* TODO: 
	inline bool BoxingStyleSpec::operator ==(const BoxingStyleSpec &rhs) const
	{
		return
			(Margin == rhs.Margin) and
			(Padding == rhs.Padding) and
			(FrameMaterial == rhs.FrameMaterial) and
			(FrameIsVisible == rhs.FrameIsVisible)
	}
	
	inline bool BoxingStyleSpec::operator !=(const BoxingStyleSpec &rhs) const
	{
		return
			(Margin != rhs.Margin) or
			(Padding != rhs.Padding) or
			(FrameMaterial != rhs.FrameMaterial) or
			(FrameIsVisible != rhs.FrameIsVisible)
	}
	*/
	
	inline bool BoxingStyleSpec::GetIsDefault() const
	{
		return
			(Margin == BoxThicknessSpec::Unspecified) and
			(Padding == BoxThicknessSpec::Unspecified) and
			(FrameMaterial == MaterialSpec::Unspecified) and
			(FrameIsVisible == BoxFrameVisibilitySpec::Unspecified);
	}
	
	inline bool BoxingStyleSpec::GetIsFullySpecified() const
	{
		return
			Margin.GetIsFullySpecified() and
			Padding.GetIsFullySpecified() and
			FrameMaterial.GetIsFullySpecified() and
			FrameIsVisible.GetIsFullySpecified();
	}
	
	inline bool BoxingStyleSpec::GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model, const FlowStyleSpec &flows) const
	{
		return
			Margin.GetIsFullySpecified(flows) and
			Padding.GetIsFullySpecified(flows) and
			FrameMaterial.GetIsFullySpecified(colors, model) and
			FrameIsVisible.GetIsFullySpecified();
	}
	
	inline BoxingStyleSpec BoxingStyleSpec::Cascade(const BoxingStyleSpec &upper) const
	{
		return
			BoxingStyleSpec
			{
				Margin.Cascade(upper.Margin),
				Padding.Cascade(upper.Padding),
				FrameMaterial.Cascade(upper.FrameMaterial),
				FrameIsVisible.Cascade(upper.FrameIsVisible)
			};
	}
	
	inline BoxingStyle BoxingStyleSpec::Compute
	(
		const ColorStyle &colors,
		const ModelStyle &model,
		const Flow &flow,
		std::optional<std::reference_wrapper<const BoxingStyle>> parent
	) const
	{
		return
			BoxingStyle
			{
				Margin.Compute(flow, parent ? parent->get().Margin : std::optional<BoxThickness>(std::nullopt)),
				Padding.Compute(flow, parent ? parent->get().Padding : std::optional<BoxThickness>(std::nullopt)),
				FrameMaterial.Compute(colors, model, parent ? (const Material &)(parent->get().FrameMaterial) : std::optional<std::reference_wrapper<const Material>>(std::nullopt)),
				FrameIsVisible.Compute(parent ? parent->get().FrameIsVisible : std::optional<bool>(std::nullopt))
			};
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
