#ifndef Unicorn_Xr_SizeSpecs_hpp
#define Unicorn_Xr_SizeSpecs_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_operations.hpp>

namespace Unicorn
{
namespace Xr
{
	/*!
		\brief Represents minimum, preferred, and maximum sizes.
	*/
	struct SizeSpecs
	{
		public:
			SizeSpecs() :
				SizeSpecs
				(
					boost::qvm::zero_vec<double, 3>(),
					boost::qvm::zero_vec<double, 3>(),
					boost::qvm::zero_vec<double, 3>()
				)
			{
			}

			explicit SizeSpecs
			(
				const boost::qvm::vec<double, 3> &minimum,
				const boost::qvm::vec<double, 3> &preferred,
				const boost::qvm::vec<double, 3> &maximum
			) :
				Minimum(minimum),
				Preferred(preferred),
				Maximum(maximum)
			{
			}

			boost::qvm::vec<double, 3> Minimum;
			boost::qvm::vec<double, 3> Preferred;
			boost::qvm::vec<double, 3> Maximum;
	};

	inline bool operator==(const SizeSpecs &left, const SizeSpecs &right)
	{
		return
			(left.Minimum == right.Minimum) &&
			(left.Preferred == right.Preferred) &&
			(left.Maximum == right.Maximum);
	}

	inline bool operator!=(const SizeSpecs &left, const SizeSpecs &right)
	{
		return
			(left.Minimum != right.Minimum) ||
			(left.Preferred != right.Preferred) ||
			(left.Maximum != right.Maximum);
	}

	inline SizeSpecs operator+(const SizeSpecs &left, const boost::qvm::vec<double,3 > &right)
	{
		return
			SizeSpecs
			(
				left.Minimum + right,
				left.Preferred + right,
				left.Maximum + right
			);
	}

	inline SizeSpecs operator-(const SizeSpecs &left, const boost::qvm::vec<double,3 > &right)
	{
		return
			SizeSpecs
			(
				left.Minimum - right,
				left.Preferred - right,
				left.Maximum - right
			);
	}
}
}

#endif
