#ifndef Unicorn_Aux_Geolocation_RelativeMeasurer_hpp
#define Unicorn_Aux_Geolocation_RelativeMeasurer_hpp

#include <memory>

#include "Pose.hpp"
#include "Measurer.hpp"

namespace Unicorn::Aux::Geolocation
{
	/*!
		\brief Represents a Measurer that combines a relative pose sensor with a Measurer for the origin.
	*/
	class RelativeMeasurer :
		public Measurer
	{
		public:
			template <typename H>
			boost::signals2::connection AddRelativePoseChangedHandler(H &&handler)
			{ return mRelativeChanged.connect(std::forward<H>(handler)); }
		protected:
			RelativeMeasurer(const std::shared_ptr<Measurer> &originMeasurer);

			void SetOriginMeasurer(const std::shared_ptr<Measurer> &originMeasurer);

			// TODO: Use ApproximatePose.
			void SetRelativePose(const Pose &newRelativePose);
		private:
			std::shared_ptr<Measurer> mOrigin;

			boost::signals2::signal<void (const Pose &oldValue, const Pose &newValue)>
			mRelativeChanged;

			Pose mRelative;

			using Measurer::SetStatus;

			void UpdateStatus();
	};
}

#endif
