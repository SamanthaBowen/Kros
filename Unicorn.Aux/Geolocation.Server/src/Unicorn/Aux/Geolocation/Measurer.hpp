#ifndef Unicorn_Aux_Geolocation_Measurer_hpp
#define Unicorn_Aux_Geolocation_Measurer_hpp

#include <boost/signals2/signal.hpp>

#include "Status.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
	class Measurer
	{
		public:
			Status GetStatus() const;

			template <typename H>
			boost::signals2::connection AddStatusChangedHandler(H &&handler)
			{ return mStatusChanged.connect(std::forward<H>(handler)); }
		protected:
			void SetStatus(const Status &newStatus);
		private:
			boost::signals2::signal<void (const Status &oldValue, const Status &newValue)> mStatusChanged;

			Status mStatus;
	};
}
}
}

#endif
