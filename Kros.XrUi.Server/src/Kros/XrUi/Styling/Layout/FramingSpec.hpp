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

#ifndef Kros_XrUi_Styling_Layout_FramingSpec_hpp
#define Kros_XrUi_Styling_Layout_FramingSpec_hpp

#include "../Flow.hpp"
#include "Framing.hpp"
#include "FramingFacesSpec.hpp"

namespace Kros::XrUi::Styling
{
	struct FramingSpec
	{
		static const FramingSpec Unspecified;
		static const FramingSpec Inherit;
		static constexpr const Framing None = Framing::None;

		FramingFacesSpec Faces;

		constexpr FramingSpec();
		constexpr FramingSpec(const Framing &other);
		FramingSpec(const FramingFacesSpec &faces);

		constexpr explicit operator Framing() const;

		constexpr bool operator ==(const FramingSpec &rhs) const;
		constexpr bool operator !=(const FramingSpec &rhs) const;

		constexpr bool GetIsFullySpecified() const;

		FramingSpec GetCascaded(const FramingSpec &upper) const;
		void Cascade(const FramingSpec &upper);
		Framing Compute(const Framing *parent, Flow flow) const;
	};

	inline constexpr FramingSpec::FramingSpec()
	{
	}

	inline constexpr FramingSpec::FramingSpec(const Framing &other) :
		Faces(other.Faces)
	{
	}

	inline FramingSpec::FramingSpec(const FramingFacesSpec &faces) :
		Faces(faces)
	{
	}

	inline constexpr FramingSpec::operator Framing() const
	{
		return
			Framing
			{
				FramingFaces(Faces)
			};
	}

	inline constexpr bool FramingSpec::operator ==(const FramingSpec &rhs) const
	{
		return Faces == rhs.Faces;
	}

	inline constexpr bool FramingSpec::operator !=(const FramingSpec &rhs) const
	{
		return Faces != rhs.Faces;
	}

	inline constexpr bool FramingSpec::GetIsFullySpecified() const
	{
		return Faces.GetIsFullySpecified();
	}

	inline FramingSpec FramingSpec::GetCascaded(const FramingSpec &upper) const
	{
		return
			FramingSpec
			{
				Faces.GetCascaded(upper.Faces)
			};
	}

	inline void FramingSpec::Cascade(const FramingSpec &upper)
	{
		Faces.Cascade(upper.Faces);
	}
}

#endif
