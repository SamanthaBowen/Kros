#ifndef Unicorn_Aux_Geolocation_Status_hpp
#define Unicorn_Aux_Geolocation_Status_hpp

#include "ApproximateLocation.hpp"
#include "ApproximateOrientation.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
	struct Status
	{
		std::optional<ApproximateLocation> Location;
		std::optional<ApproximateOrientation> Orientation;

		constexpr Status() = default;
		Status(const ApproximateLocation &location, const ApproximateOrientation &orientation);

		Status
		(
			const std::optional<ApproximateLocation> &location,
			const std::optional<ApproximateOrientation> &orientation
		);

		//Status OffsetBy(const ApproximatePose &offset) const;
	};

	inline Status::Status(const ApproximateLocation &location, const ApproximateOrientation &orientation) :
		Location(location),
		Orientation(orientation)
	{
	}

	inline Status::Status
	(
		const std::optional<ApproximateLocation> &location,
		const std::optional<ApproximateOrientation> &orientation
	) :
		Location(location),
		Orientation(orientation)
	{
	}

	/*
	inline Status Status::OffsetBy(const ApproximatePose &offset) const
	{
		return
			Status
			(
				Location ?
					std::make_optional<ApproximateLocation>(*Location + (offset.Orientation * offset.Position)) :
					std::nullopt,
				Orientation ?
					std::make_optional<ApproximateOrientation>(offset.Orientation * *Orientation) :
					std::nullopt
			);
	}
	*/
}
}
}

#endif
