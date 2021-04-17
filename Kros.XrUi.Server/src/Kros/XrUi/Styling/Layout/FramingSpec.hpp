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

		FramingSpec Cascade(const FramingSpec &upper) const;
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

	inline FramingSpec FramingSpec::Cascade(const FramingSpec &upper) const
	{
		return
			FramingSpec
			{
				Faces.Cascade(upper.Faces)
			};
	}
}

#endif
