#ifndef Kros_XrUi_Scenes_Lighting_LightAttenuation_hpp
#define Kros_XrUi_Scenes_Lighting_LightAttenuation_hpp

namespace Kros::XrUi::Scenes
{
	struct LightAttenuation
	{
		// TODO: Use units.
		double Constant;
		double Linear;
		double Quadratic;

		constexpr LightAttenuation();
		constexpr LightAttenuation(double constant, double linear, double quadratic);
	};

	inline constexpr LightAttenuation::LightAttenuation() :
		Constant(0),
		Linear(0),
		Quadratic(1)
	{
	}

	inline constexpr LightAttenuation::LightAttenuation(double constant, double linear, double quadratic) :
		Constant(constant),
		Linear(linear),
		Quadratic(quadratic)
	{
	}
}

#endif
