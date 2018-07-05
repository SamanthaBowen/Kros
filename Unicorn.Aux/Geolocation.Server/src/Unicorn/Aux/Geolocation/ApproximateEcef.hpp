#ifndef Unicorn_Aux_Geolocation_ApproximateEcef_hpp
#define Unicorn_Aux_Geolocation_ApproximateEcef_hpp

#include <Unicorn/Utils/Math/BoostExtension/approximate.hpp>

#include "Ecef.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
	class ApproximateEcef
	{
		public:
			ApproximateEcef(const Ecef &mean, const boost::qvm::mat<double, 3, 3> &varianceMatrix);
			ApproximateEcef(const Ecef &exactValue);

			explicit operator Ecef() const;

			const Ecef &mean() const;

			// TODO: Document that this is also called the Covariance Matrix.
			// TODO: Document that each element is in meters^2.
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
}
}

#endif
