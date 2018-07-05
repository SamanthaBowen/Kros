#ifndef Unicorn_Aux_Geolocation_RelativeMeasurer_hpp
#define Unicorn_Aux_Geolocation_RelativeMeasurer_hpp

#include <memory>

#include "ApproximatePose.hpp"
#include "Measurer.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
	class RelativeMeasurer :
		public Measurer
	{
		public:
			template <typename H>
			boost::signals2::connection AddRelativePoseChangedHandler(H &&handler)
			{ return mRelativeChanged.connect(std::forward<H>(handler)); }
		protected:
			void SetOriginMeasurer(const std::shared_ptr<Measurer> &originMeasurer);
			void SetRelativePose(const ApproximatePose &newRealtivePose);
		private:
			std::shared_ptr<Measurer> mOrigin;

			boost::signals2::signal<void (const ApproximatePose &oldValue, const ApproximatePose &newValue)>
			mRelativeChanged;

			ApproximatePose mRelative;

			using Measurer::SetStatus;

			void UpdateStatus();
	};
}
}
}

#endif
