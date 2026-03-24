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

#ifndef Kros_XrUi_Styling_Groups_BoxingStyleSpec_hpp
#define Kros_XrUi_Styling_Groups_BoxingStyleSpec_hpp

#include <optional>

#include "BoxingStyle.hpp"
#include "../BoxThicknessSpec.hpp"
#include "../MaterialSpec.hpp"

namespace Kros::XrUi::Styling
{
	class ColorStyleSpec;
	class FlowStyleSpec;

	struct BoxingStyleSpec
	{
		static const BoxingStyleSpec Unspecified;
		static const BoxingStyleSpec Inherit;

		MaterialSpec FrameMaterial;
		// TODO: other Frame stuff
		
		constexpr BoxingStyleSpec();
		constexpr BoxingStyleSpec(MaterialSpecOption frameMaterial);
		BoxingStyleSpec(MaterialSpec frameMaterial);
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
		BoxingStyleSpec GetCascaded(const BoxingStyleSpec &upper) const;
		void Cascade(const BoxingStyleSpec &upper);
		
		BoxingStyle Compute
		(
			const ColorStyle &colors,
			const ModelStyle &model,
			const Flow &flow,
			std::optional<std::reference_wrapper<const BoxingStyle>> parent
		) const;
	};

	inline constexpr BoxingStyleSpec::BoxingStyleSpec()
	{
	}

	inline constexpr BoxingStyleSpec::BoxingStyleSpec(MaterialSpecOption frameMaterial) :
		FrameMaterial(frameMaterial)
	{
	}

	inline BoxingStyleSpec::BoxingStyleSpec(MaterialSpec frameMaterial) :
		FrameMaterial(frameMaterial)
	{
	}

	inline BoxingStyleSpec::BoxingStyleSpec(const BoxingStyle &other) :
		FrameMaterial(other.FrameMaterial)
	{
	}

	inline BoxingStyleSpec::BoxingStyleSpec(BoxingStyle &&other) :
		FrameMaterial(std::move(other.FrameMaterial))
	{
	}

	inline const BoxingStyleSpec BoxingStyleSpec::Unspecified {};
	inline const BoxingStyleSpec BoxingStyleSpec::Inherit { MaterialSpec::Inherit };

	inline BoxingStyleSpec::operator BoxingStyle() const
	{
		return
			BoxingStyle
			{
				(const Scenes::Material &)(FrameMaterial)
			};
	}

	/* TODO: 
	inline bool BoxingStyleSpec::operator ==(const BoxingStyleSpec &rhs) const
	{
		return
			(FrameMaterial == rhs.FrameMaterial) and
			(FrameIsVisible == rhs.FrameIsVisible)
	}

	inline bool BoxingStyleSpec::operator !=(const BoxingStyleSpec &rhs) const
	{
		return
			(FrameMaterial != rhs.FrameMaterial) or
			(FrameIsVisible != rhs.FrameIsVisible)
	}
	*/

	inline bool BoxingStyleSpec::GetIsDefault() const
	{
		return
			(FrameMaterial == MaterialSpec::Unspecified);
	}

	inline bool BoxingStyleSpec::GetIsFullySpecified() const
	{
		return
			FrameMaterial.GetIsFullySpecified();
	}

	inline bool BoxingStyleSpec::GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model, const FlowStyleSpec &flows) const
	{
		return
			FrameMaterial.GetIsFullySpecified(colors, model);
	}

	inline BoxingStyleSpec BoxingStyleSpec::GetCascaded(const BoxingStyleSpec &upper) const
	{
		return
			BoxingStyleSpec
			{
				FrameMaterial.GetCascaded(upper.FrameMaterial)
			};
	}

	inline void BoxingStyleSpec::Cascade(const BoxingStyleSpec &upper)
	{
		FrameMaterial.Cascade(upper.FrameMaterial);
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
				FrameMaterial.Compute
				(
					colors, model,
					parent
						? (const Scenes::Material &)(parent->get().FrameMaterial)
						: std::optional<std::reference_wrapper<const Scenes::Material>>(std::nullopt))
			};
	}
}

#endif
