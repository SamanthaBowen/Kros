#ifndef Unicorn_Xr_TestRay_hpp
#define Unicorn_Xr_TestRay_hpp

#include "Unicorn/Xr/StylableEntity.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Xr::Tests
{
	class TestRay :
		public StylableEntity
	{
		public:
			TestRay();
			virtual ~TestRay();

			using Entity::SetPose;
			using Entity::SetPosition;
			using Entity::SetOrientation;

			void SetDirection(boost::qvm::vec<double, 3> direction);
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			boost::units::quantity<boost::units::si::length> mSkip;
			boost::units::quantity<boost::units::si::length> mLength;
			std::unique_ptr<detail::Parts::Cube> mCube;

			void UpdateCube();
	};
}

#endif
