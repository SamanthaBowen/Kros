/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Aux_Input_Action_hpp
#define Kros_Aux_Input_Action_hpp

#include <memory>
#include <typeindex>

#include <Kros/Utils/Text/utf.hpp>

#include "Variable.hpp"
#include "Signal.hpp"

namespace Kros::Aux::Input
{
	class ActionSet;

	namespace detail
	{
		class ActionImpl;
		class ActionSetImpl;
	}

	//! \brief Action metadata.
	struct ActionInfo
	{
		Utils::Text::utf8 Name;
	};

	/*!
		\brief Represents an intended action by the user, from an ActionSet made available by an InputMethod.

		This is analogous to OpenXR's XrAction.

		\tparam T The action value type (or void to include all value types).
	*/
	template <typename T = void>
	class Action;

	/*!
		\brief Void specialization of Action where void represents an unknown type.

		Since the value type is treated as unknown, this also serves as a base class of all Actions.
	*/
	template <>
	class Action<void>
	{
		friend ActionSet;
		friend detail::ActionSetImpl;

		template <typename U>
		friend class Input::Action;

		public:
			bool operator==(const Action &rhs) const;
			bool operator!=(const Action &rhs) const;
			size_t hash_code() const;

			ActionSet GetActionSet() const;
			const Utils::Text::utf8 &GetId() const;

			//! \brief Get the action value type.
			std::type_index GetType() const;

			const ActionInfo &GetInfo() const;
		private:
			const detail::ActionImpl *mImpl;

			Action(const detail::ActionImpl *impl);
	};

	template <typename T>
	class Action :
		public Action<void>
	{
		public:
			template <typename U>
			explicit Action(Action<U> other);
		private:
			Action(const detail::ActionImpl *impl);
	};

	//! \brief Action that is performed through a variable.
	template <typename T>
	using VariableAction = Action<std::shared_ptr<Variable<T>>>;

	//! \brief Action that is presented to the user through an event provider (e.g. caps lock indicator).
	template <typename T>
	using OutSignalAction = Action<std::shared_ptr<OutSignal<T>>>;

	//! \brief Action that is performed by the user through an event (e.g. input text action).
	template <typename T>
	using InSignalAction = Action<std::shared_ptr<InSignal<T>>>;

	std::string to_string(Action<void> obj);
}

#include "ActionSet.hpp"

namespace Kros::Aux::Input
{
	inline std::string to_string(Action<void> obj)
	{
		return obj.GetActionSet().GetId().ReverseDomainName + "." + obj.GetId();
	}

	template <typename T>
	inline Action<T>::Action(const detail::ActionImpl *impl) :
		Action<void>(impl)
	{
	}

	template <typename T>
	template <typename U>
	inline Action<T>::Action(Action<U> other) :
		Action<void>(other.mImpl)
	{
		if (other.GetType() != typeid(T))
			throw std::logic_error("Wrong action type.");
	}

	inline bool Action<void>::operator==(const Action<void> &rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool Action<void>::operator!=(const Action<void> &rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t Action<void>::hash_code() const
	{
		return std::hash<decltype(mImpl)>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Aux::Input::Action<void>>
	{
		size_t operator()(Kros::Aux::Input::Action<void> obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
