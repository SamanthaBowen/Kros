#ifndef Unicorn_Aux_Geolocation_Measurer_hpp
#define Unicorn_Aux_Geolocation_Measurer_hpp

#include <boost/signals2/signal.hpp>

#include "Status.hpp"

namespace Unicorn::Aux::Geolocation
{
	//! \brief Represents a sensor or measurement device that provides position and orientation information in Earth's reference frame.
	class Measurer
	{
		public:
			// TODO: This should be Space instead of Status?
			//! \brief Gets the measured position and orientation.
			Status GetStatus() const;

			//! \param handler A function object with signiture `void (const Status& oldValue, const Status& newValue)`.
			template <typename Handler>
			boost::signals2::connection AddStatusChangedHandler(Handler &&handler);
		protected:
			void SetStatus(const Status &newStatus);
		private:
			boost::signals2::signal<void (const Status &oldValue, const Status &newValue)> mStatusChanged;

			Status mStatus;
	};

	template <typename Handler>
	inline boost::signals2::connection Measurer::AddStatusChangedHandler(Handler &&handler)
	{
		return mStatusChanged.connect(std::forward<Handler>(handler));
	}
}

#endif
