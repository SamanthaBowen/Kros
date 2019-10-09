#ifndef Unicorn_Xr_Styling_BoxingStyle_hpp
#define Unicorn_Xr_Styling_BoxingStyle_hpp

#include "BoxThicknessSpec.hpp"
#include "MaterialSpec.hpp"

namespace Unicorn::Xr::Styling
{
	class Flow;
	
	struct BoxingStyle
	{
		BoxThickness Margin;
		BoxThickness Padding;
		Utils::poly_any<Material> FrameMaterial;
		// TODO: other Frame stuff
	};
	
	struct BoxingStyleSpec
	{
		BoxThicknessSpec Margin;
		BoxThicknessSpec Padding;
		MaterialSpec FrameMaterial;
		// TODO: other Frame stuff
		
		/* TODO: 
		bool operator ==(const BoxingStyleSpec &rhs) const;
		bool operator !=(const BoxingStyleSpec &rhs) const;
		*/
		
		bool GetIsFullySpecified() const;
		BoxingStyle Calculate(const Flow &flow, const Style &parent) const;
	};
	
	/* TODO: 
	inline bool BoxingStyleSpec::operator ==(const BoxingStyleSpec &rhs) const
	{
		return
			(Margin == rhs.Margin) and
			(Padding == rhs.Padding) and
			(FrameMaterial == rhs.FrameMaterial);
	}
	
	inline bool BoxingStyleSpec::operator !=(const BoxingStyleSpec &rhs) const
	{
		return
			(Margin != rhs.Margin) or
			(Padding != rhs.Padding) or
			(FrameMaterial != rhs.FrameMaterial);
	}
	*/
	
	inline bool BoxingStyleSpec::GetIsFullySpecified() const
	{
		return FrameMaterial.GetIsFullySpecified();
	}
	
	inline BoxingStyle BoxingStyleSpec::Calculate(const Flow &flow, const BoxingStyle &parent) const
	{
		return
			BoxingStyle
			{
				Margin.Calculate(flow, parent.Margin),
				Padding.Calculate(flow, parent.Parent),
				FrameMaterial.Calculate(flow, parent.FrameMaterial)
			};
	}
}

#endif
