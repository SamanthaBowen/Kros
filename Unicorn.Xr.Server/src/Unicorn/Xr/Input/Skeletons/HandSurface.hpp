#ifndef Unicorn_Xr_Input_Skeletons_HandSurface_hpp
#define Unicorn_Xr_Input_Skeletons_HandSurface_hpp

#include <memory>
#include <Unicorn/Aux/Input/Variable.hpp>

#include "Unicorn/Xr/Geometry/Quantities.hpp"
#include "EndSite.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	/*!
		\brief Represents a surface of a Hand.
	*/
	class HandSurface
	{
		public:
			EndSite Center;

			// TODO: std::shared_ptr<Aux::Input::State<const boost::qvm::vec<Geometry::Length, 2>>> GetSizeState() const;
			// TODO: void SetSizeState(std::shared_ptr<Aux::Input::State<const boost::qvm::vec<Geometry::Length, 2>>> sizeState);
			// TODO: Curvature States?
		private:
			// TODO: std::shared_ptr<Aux::Input::State<const boost::qvm::vec<Geometry::Length, 2>>> mSizeState;
			// TODO: mAutoSizeState;
			// TODO: mWidthState? mHeightState? Construct SizeState in GetSizeState?
	};
}

#endif
