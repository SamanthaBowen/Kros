#ifndef Unicorn_Aux_Media_Video_Optics_ViewOpticsState_hpp
#define Unicorn_Aux_Media_Video_Optics_ViewOpticsState_hpp

#include <optional>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Geometry/Fov.hpp>

#include "Projection.hpp"
#include "LensDistortion.hpp"

namespace Unicorn::Aux::Media::Video::Optics
{
	class ViewOpticsState
	{
		public:
			boost::qvm::vec<double, 2> GetFocalLengthsBySensorSize() const;
			boost::qvm::vec<double, 2> GetPrincipalOffsetBySensorSize() const;
			Projection GetProjection() const;
			Utils::Geometry::Fov GetFov() const;
			const std::optional<LensDistortion> &GetLensDistortion() const;
		private:
			boost::qvm::vec<double, 2> mFocalLengthsBySensorSize;
			boost::qvm::vec<double, 2> mPrincipalOffsetBySensorSize;
			Projection mProjection;
			std::optional<LensDistortion> mLensDistortion;
	};

	inline boost::qvm::vec<double, 2> ViewOpticsState::GetFocalLengthsBySensorSize() const
	{
		return mFocalLengthsBySensorSize;
	}

	inline boost::qvm::vec<double, 2> ViewOpticsState::GetPrincipalOffsetBySensorSize() const
	{
		return mPrincipalOffsetBySensorSize;
	}

	inline Projection ViewOpticsState::GetProjection() const
	{
		return mProjection;
	}

	inline const std::optional<LensDistortion> &ViewOpticsState::GetLensDistortion() const
	{
		return mLensDistortion;
	}
}

#endif
