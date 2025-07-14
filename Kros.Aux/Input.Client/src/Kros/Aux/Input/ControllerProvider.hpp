#ifndef Kros_Aux_Input_ControllerProvider_hpp
#define Kros_Aux_Input_ControllerProvider_hpp

#include <boost/signals2/signal.hpp>

#include "Controller.hpp"

namespace Kros::Aux::Input
{
	class ControllerProvider
	{
		public:
			std::vector<std::shared_ptr<Controller>> GetControllers() const;

			template <typename Handler>
			boost::signals2::connection AddControllerAddedHandler(Handler&& handler) const;

			template <typename Handler>
			boost::signals2::connection AddControllerRemovedHandler(Handler&& handler) const;
		protected:
			void AddController(std::shared_ptr<Controller> controller);
			void RemoveController(const std::shared_ptr<Controller>& controller);
		private:
			boost::signals2::signal<void (std::shared_ptr<Controller>)> mControllerAdded;
			boost::signals2::signal<void (std::shared_ptr<Controller>)> mControllerRemoved;
	};
}

#endif
