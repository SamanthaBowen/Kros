#ifndef Xr_Quaternion_hpp
#define Xr_Quaternion_hpp

#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_operations.hpp>

namespace Xr
{
	class Quaternion
	{
		public:
			constexpr Quaternion(XrQuaternionf value);

			constexpr operator XrQuaternionf() const;
			explicit operator boost::qvm::quat<double>() const;
		private:
			XrQuaternionf mInternal;
	};

	inline constexpr Quaternion::Quaternion(XrQuaternionf value) :
		mInternal(value)
	{
	}

	inline constexpr Quaternion::operator XrQuaternionf() const
	{
		return mInternal;
	}
	
	inline Quaternion::operator boost::qvm::quat<double>() const
	{
		return
			boost::qvm::normalized
			(
				boost::qvm::quat<double>
				{
					mInternal.w,
					mInternal.x,
					mInternal.y,
					mInternal.z
				}
			);
	}
}

#endif
