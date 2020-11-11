#ifndef Unicorn_Aux_Media_Video_Optics_LensRadialDistortion_hpp
#define Unicorn_Aux_Media_Video_Optics_LensRadialDistortion_hpp

#include <vector>

namespace Unicorn::Aux::Media::Video::Optics
{
	//! \brief Represents the radial components of a LensDistortion.
	class LensRadialDistortion
	{
		public:
			LensRadialDistortion(std::initializer_list<double> numeratorCoefficients, std::initializer_list<double> denominatorCoefficients);
			LensRadialDistortion(std::vector<double> numeratorCoefficients, std::vector<double> denominatorCoefficients);

			const std::vector<double> &GetNumeratorCoefficients() const;
			const std::vector<double> &GetDenominatorCoefficients() const;

			double GetNumeratorCoefficient(size_t index) const;
			double GetDenominatorCoefficient(size_t index) const;
		private:
			std::vector<double> mNumerator;
			std::vector<double> mDenominator;
	};

	inline LensRadialDistortion::LensRadialDistortion
	(
		std::initializer_list<double> numeratorCoefficients, std::initializer_list<double> denominatorCoefficients
	) :
		mNumerator(numeratorCoefficients),
		mDenominator(denominatorCoefficients)
	{
		// TODO: Omit trailing zero coefficients? Or do we want to keep indication of how well calibrated this supposedly is?
	}

	inline LensRadialDistortion::LensRadialDistortion(std::vector<double> numeratorCoefficients, std::vector<double> denominatorCoefficients) :
		mNumerator(std::move(numeratorCoefficients)),
		mDenominator(std::move(denominatorCoefficients))
	{
		// TODO: Omit trailing zero coefficients? Or do we want to keep indication of how well calibrated this supposedly is?
	}

	inline const std::vector<double> &LensRadialDistortion::GetNumeratorCoefficients() const
	{
		return mNumerator;
	}

	inline const std::vector<double> &LensRadialDistortion::GetDenominatorCoefficients() const
	{
		return mDenominator;
	}

	inline double LensRadialDistortion::GetNumeratorCoefficient(size_t index) const
	{
		if (index < mNumerator.size())
			return mNumerator[index];
		else
			return 0;
	}

	inline double LensRadialDistortion::GetDenominatorCoefficient(size_t index) const
	{
		if (index < mDenominator.size())
			return mDenominator[index];
		else
			return 0;
	}
}

#endif
