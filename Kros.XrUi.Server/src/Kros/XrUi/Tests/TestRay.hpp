#ifndef Kros_XrUi_TestRay_hpp
#define Kros_XrUi_TestRay_hpp

#include "Kros/XrUi/StylableEntity.hpp"

namespace Kros::XrUi::detail::Parts
{
	class Cube;
}

namespace Kros::XrUi::Tests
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
