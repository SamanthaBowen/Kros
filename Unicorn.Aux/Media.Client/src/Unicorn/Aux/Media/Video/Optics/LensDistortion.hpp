#ifndef Unicorn_Aux_Media_Video_Optics_LensDistortion_hpp
#define Unicorn_Aux_Media_Video_Optics_LensDistortion_hpp

#include <vector>
#include <boost/qvm/vec.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

#include "LensRadialDistortion.hpp"

namespace Unicorn::Aux::Media::Video::Optics
{
	class LensDistortion
	{
		public:
			using Angle = boost::units::quantity<boost::units::si::plane_angle>;

			const LensRadialDistortion &GetRadial() const;
			boost::qvm::vec<double, 2> GetTangential() const;
			const std::vector<boost::qvm::vec<double, 2>> &GetThinPrism() const;
			boost::qvm::vec<Angle, 2> GetTilt() const;
		private:
			LensRadialDistortion mRadial;
			boost::qvm::vec<double, 2> mTangential;
			std::vector<boost::qvm::vec<double, 2>> mThinPrism;
			boost::qvm::vec<Angle, 2> mTilt;
	};

	inline const LensRadialDistortion &LensDistortion::GetRadial() const
	{
		return mRadial;
	}

	inline boost::qvm::vec<double, 2> LensDistortion::GetTangential() const
	{
		return mTangential;
	}

	inline const std::vector<boost::qvm::vec<double, 2>> &LensDistortion::GetThinPrism() const
	{
		return mThinPrism;
	}

	inline boost::qvm::vec<LensDistortion::Angle, 2> LensDistortion::GetTilt() const
	{
		return mTilt;
	}
}

#endif
