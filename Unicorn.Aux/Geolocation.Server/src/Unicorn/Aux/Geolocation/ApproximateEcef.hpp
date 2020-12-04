#ifndef Unicorn_Aux_Geolocation_ApproximateEcef_hpp
#define Unicorn_Aux_Geolocation_ApproximateEcef_hpp

#include <Unicorn/Utils/Math/BoostExtension/approximate.hpp>

#include "Ecef.hpp"

namespace Unicorn::Aux::Geolocation
{
	class ApproximateEcef
	{
		public:
			ApproximateEcef(const Ecef &mean, const boost::qvm::mat<double, 3, 3> &varianceMatrix);
			ApproximateEcef(const Ecef &exactValue);

			explicit operator Ecef() const;

			const Ecef &mean() const;

			/*!
				\brief Get the covariance matrix.

				Each element is in meters^2.

				\return The covariance matrix.
			*/
			const boost::qvm::mat<double, 3, 3> &variance() const;
		private:
			Ecef mMean;
			boost::qvm::mat<double, 3, 3> mVarianceMatrix;
	};

	inline const Ecef &ApproximateEcef::mean() const
	{
		return mMean;
	}

	inline const boost::qvm::mat<double, 3, 3> &ApproximateEcef::variance() const
	{
		return mVarianceMatrix;
	}
}

#endif
