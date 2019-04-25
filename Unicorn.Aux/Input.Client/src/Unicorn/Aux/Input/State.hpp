#ifndef Unicorn_Aux_Input_State_hpp
#define Unicorn_Aux_Input_State_hpp

#include <boost/signals2/signal.hpp>

#include "Source.hpp"

namespace Unicorn::Aux::Input
{
	template <typename T>
	class State;

	template <typename T>
	class State<const T> :
		public Source
	{
		public:
			using ValueChangedEvent = typename boost::signals2::signal<void (const T &oldValue, const T &newValue)>;
			using ValueChangedHandler = typename ValueChangedEvent::slot_type;

			virtual ~State() = default;

			virtual T GetValue() const = 0;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) = 0;
	};

	template <typename T>
	class State :
		public State<const T>
	{
		public:
			virtual ~State() = default;

			virtual void SetValue(const T &value) = 0;
	};
}

#endif
