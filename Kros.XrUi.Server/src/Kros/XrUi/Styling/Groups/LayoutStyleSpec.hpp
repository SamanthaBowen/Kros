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

#ifndef Kros_XrUi_Styling_Groups_LayoutStyleSpec_hpp
#define Kros_XrUi_Styling_Groups_LayoutStyleSpec_hpp

#include <Kros/Utils/Hash/hash.hpp>
#include "Kros/XrUi/Styling/BoxThicknessSpec.hpp"
#include "Kros/XrUi/Styling/Layout/SizeSpec.hpp"
#include "Kros/XrUi/Styling/Layout/ResizabilitySpec.hpp"
#include "Kros/XrUi/Styling/Layout/FramingSpec.hpp"
#include "LayoutStyle.hpp"

namespace Kros::XrUi::Styling
{
	struct LayoutStyleSpec
	{
		public:
			static const LayoutStyleSpec Unspecified;
			static const LayoutStyleSpec Inherit;

			SizeSpec Size;
			//SizeSpec SizeMinimums;
			//SizeSpec SizeMaximums;
			BoxThicknessSpec Margin;
			BoxThicknessSpec Padding;
			ResizabilitySpec Resizability;
			FramingSpec Framing;

			LayoutStyleSpec();
			LayoutStyleSpec(const SizeSpec &size);
			LayoutStyleSpec(ResizabilitySpec resizability);
			LayoutStyleSpec(const SizeSpec &size, ResizabilitySpec resizability);
			LayoutStyleSpec(BoxThicknessSpec margin, BoxThicknessSpec padding);
			LayoutStyleSpec(const FramingSpec &framing);

			LayoutStyleSpec(const SizeSpec &size, BoxThicknessSpec margin, BoxThicknessSpec padding);

			LayoutStyleSpec
			(
				const SizeSpec &size, ResizabilitySpec resizability,
				BoxThicknessSpec margin, BoxThicknessSpec padding
			);

			LayoutStyleSpec
			(
				BoxThicknessSpec margin, BoxThicknessSpec padding,
				const FramingSpec &framing
			);

			LayoutStyleSpec
			(
				const SizeSpec &size, ResizabilitySpec resizability,
				BoxThicknessSpec margin, BoxThicknessSpec padding,
				const FramingSpec &framing
			);

			/*
			LayoutStyleSpec
			(
				const SizeSpec &size,
				const SizeSpec &sizeMinimums,
				const SizeSpec &sizeMaximums
			);
			*/

			/* TODO: constexpr */ explicit operator LayoutStyle() const;

			bool operator ==(const LayoutStyleSpec &rhs) const;
			bool operator !=(const LayoutStyleSpec &rhs) const;

			// TODO: size_t hash_code() const;

			bool GetIsDefault() const;
			bool GetIsFullySpecified(const FlowStyleSpec &flows) const;
			LayoutStyleSpec GetCascaded(const LayoutStyleSpec &upper) const;
			void Cascade(const LayoutStyleSpec &upper);
			LayoutStyle Compute(std::optional<std::reference_wrapper<const LayoutStyle>> parent, const Flow &flow) const;
	};

	inline LayoutStyleSpec::LayoutStyleSpec() :
		Size(SizeSpec::Unspecified)
	{
	}

	inline LayoutStyleSpec::LayoutStyleSpec(const SizeSpec &size) :
		LayoutStyleSpec(size, ResizabilitySpec::Unspecified)
	{
	}

	inline LayoutStyleSpec::LayoutStyleSpec(ResizabilitySpec resizability) :
		LayoutStyleSpec(SizeSpec::Unspecified, resizability)
	{
	}

	inline LayoutStyleSpec::LayoutStyleSpec(const SizeSpec &size, ResizabilitySpec resizability) :
		Size(size),
		Resizability(resizability)
	{
	}

	inline LayoutStyleSpec::LayoutStyleSpec(BoxThicknessSpec margin, BoxThicknessSpec padding) :
		Margin(margin),
		Padding(padding)
	{
	}

	inline LayoutStyleSpec::LayoutStyleSpec(const FramingSpec &framing) :
		Framing(framing)
	{
	}

	inline LayoutStyleSpec::LayoutStyleSpec
	(
		BoxThicknessSpec margin, BoxThicknessSpec padding,
		const FramingSpec &framing
	) :
		Margin(margin),
		Padding(padding),
		Framing(framing)
	{
	}

	inline LayoutStyleSpec::LayoutStyleSpec(const SizeSpec &size, BoxThicknessSpec margin, BoxThicknessSpec padding) :
		Size(size),
		Margin(margin),
		Padding(padding)
	{
	}

	inline LayoutStyleSpec::LayoutStyleSpec
	(
		const SizeSpec &size, ResizabilitySpec resizability,
		BoxThicknessSpec margin, BoxThicknessSpec padding
	) :
		Size(size),
		Resizability(resizability),
		Margin(margin),
		Padding(padding)
	{
	}

	inline LayoutStyleSpec::LayoutStyleSpec
	(
		const SizeSpec &size, ResizabilitySpec resizability,
		BoxThicknessSpec margin, BoxThicknessSpec padding,
		const FramingSpec &framing
	) :
		Size(size),
		Resizability(resizability),
		Margin(margin),
		Padding(padding),
		Framing(framing)
	{
	}

	inline LayoutStyleSpec::operator LayoutStyle() const
	{
		return
			LayoutStyle
			(
				SizeComputed(Size),
				(struct Resizability)(Resizability),
				Geometry::BoxThickness(Margin),
				Geometry::BoxThickness(Padding),
				(struct Framing)(Framing)
			);
	}

	inline bool LayoutStyleSpec::operator ==(const LayoutStyleSpec &rhs) const
	{
		return
			Size == rhs.Size and
			Resizability == rhs.Resizability and
			(Margin == rhs.Margin) and
			(Padding == rhs.Padding) and
			(Framing == rhs.Framing);
	}

	inline bool LayoutStyleSpec::operator !=(const LayoutStyleSpec &rhs) const
	{
		return !(*this == rhs);
	}

	/*
	inline size_t LayoutStyleSpec::hash_code() const
	{
		return Utils::combined_hash(Size, SizeMinimums, SizeMaximums, Resizability, Framing);
	}
	*/

	inline bool LayoutStyleSpec::GetIsDefault() const
	{
		return
			(Size == SizeSpec::Unspecified) and
			(Resizability == ResizabilitySpec::Unspecified) and
			(Margin == BoxThicknessSpec::Unspecified) and
			(Padding == BoxThicknessSpec::Unspecified) and
			(Framing == FramingSpec::Unspecified);
	}

	inline bool LayoutStyleSpec::GetIsFullySpecified(const FlowStyleSpec &flows) const
	{
		return
			Size.GetIsFullySpecified(flows) and
			Resizability.GetIsFullySpecified(flows) and
			Margin.GetIsFullySpecified() and
			Padding.GetIsFullySpecified() and
			Framing.GetIsFullySpecified();
	}

	inline LayoutStyleSpec LayoutStyleSpec::GetCascaded(const LayoutStyleSpec &upper) const
	{
		return
			LayoutStyleSpec
			(
				Size.GetCascaded(upper.Size),
				Resizability.GetCascaded(upper.Resizability),
				Margin.GetCascaded(upper.Margin),
				Padding.GetCascaded(upper.Padding),
				Framing.GetCascaded(upper.Framing)
			);
	}

	inline void LayoutStyleSpec::Cascade(const LayoutStyleSpec &upper)
	{
		Size.Cascade(upper.Size);
		Resizability.Cascade(upper.Resizability);
		Margin.Cascade(upper.Margin);
		Padding.Cascade(upper.Padding);
		Framing.Cascade(upper.Framing);
	}

	inline LayoutStyle LayoutStyleSpec::Compute(std::optional<std::reference_wrapper<const LayoutStyle>> parent, const Flow &flow) const
	{
		if (parent)
		{
			return
				LayoutStyle
				(
					Size.Compute(&parent->get().Size, flow),
					Resizability.Compute(&parent->get().Resizability, flow),
					Margin.Compute(flow, parent->get().Margin),
					Padding.Compute(flow, parent->get().Padding),
					Framing.Compute(&parent->get().Framing, flow)
				);
		}
		else
		{
			return
				LayoutStyle
				(
					Size.Compute(nullptr, flow),
					Resizability.Compute(nullptr, flow),
					Margin.Compute(flow, std::nullopt),
					Padding.Compute(flow, std::nullopt),
					Framing.Compute(nullptr, flow)
				);
		}
	}
}

/* TODO: 
namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::LayoutStyleSpec>
	{
		inline size_t operator ()(const Kros::XrUi::Styling::LayoutStyleSpec &obj)
		{
			return obj.hash_code();
		}
	};
}
*/

#endif
