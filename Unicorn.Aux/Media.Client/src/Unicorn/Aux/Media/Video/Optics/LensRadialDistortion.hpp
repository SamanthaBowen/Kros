#ifndef Unicorn_Aux_Media_Video_Optics_LensRadialDistortion_hpp
#define Unicorn_Aux_Media_Video_Optics_LensRadialDistortion_hpp

#include <vector>

namespace Unicorn::Aux::Media::Video::Optics
{
	class LensRadialDistortion
	{
		public:
			const std::vector<double> &GetNumeratorCoefficients() const;
			const std::vector<double> &GetDenominatorCoefficients() const;
		private:
			std::vector<double> mNumerator;
			std::vector<double> mDenominator;
	};

	inline const std::vector<double> &LensRadialDistortion::GetNumeratorCoefficients() const
	{
		return mNumerator;
	}

	inline const std::vector<double> &LensRadialDistortion::GetDenominatorCoefficients() const
	{
		return mDenominator;
	}
}

#endif
