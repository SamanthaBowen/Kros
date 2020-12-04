#ifndef Unicorn_Aux_Input_Variable_hpp
#define Unicorn_Aux_Input_Variable_hpp

#include <boost/signals2/signal.hpp>

#include "Source.hpp"

namespace Unicorn::Aux::Input
{
	/*!
		\brief Represents a input and/or output variable of a Controller or InputMethod.

		\tparam T The variable's value type.
	*/
	template <typename T>
	class Variable;

	template <typename T>
	class Variable<const T> :
		public Source
	{
		public:
			using ValueChangedEvent = typename boost::signals2::signal<void (const T &oldValue, const T &newValue)>;
			using ValueChangedHandler = typename ValueChangedEvent::slot_type;

			virtual ~Variable() = default;

			virtual T GetValue() const = 0;

			//! \param handler A function object with signiture `void (const T& oldValue, const T& newValue)`.
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) = 0;
	};

	template <typename T>
	class Variable :
		public Variable<const T>
	{
		public:
			virtual ~Variable() = default;

			virtual void SetValue(const T &value) = 0;
	};
}

#endif
