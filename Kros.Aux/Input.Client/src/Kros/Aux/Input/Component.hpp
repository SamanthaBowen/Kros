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

#ifndef Kros_Aux_Input_Component_hpp
#define Kros_Aux_Input_Component_hpp

#include <memory>
#include <typeindex>
#include <Kros/Core/Misc/Id.hpp>

#include "ComponentInfo.hpp"
#include "Variable.hpp"
#include "Signal.hpp"

namespace Kros::Aux::Input
{
	class Session;

	namespace detail
	{
		class ComponentImpl;
	}

	/*!
		\brief Identifies a component of an input object, such as a button or an entire controller.

		\tparam T The Component value type (or void if unknown or not applicable).
	*/
	template <typename T = void>
	class Component;

	template <typename T>
	class Path;

	/*!
		\brief Void specialization of Component where void represents an unknown type.

		Since the value type is treated as unknown, this also serves as a base class of all Components.
	*/
	template <>
	class Component<void>
	{
		friend Session;

		template <typename U>
		friend class Input::Path;

		template <typename U>
		friend class Input::Component;

		public:
			bool operator==(const Component& rhs) const;
			bool operator!=(const Component& rhs) const;
			size_t hash_code() const;

			const Core::Id& GetId() const;

			//! \brief Get the Component value type (or void if not applicable).
			std::type_index GetType() const;

			const ComponentInfo& GetInfo() const;
		private:
			const detail::ComponentImpl* mImpl;

			Component(const detail::ComponentImpl* impl);
	};

	template <typename T>
	class Component :
		public Component<void>
	{
		template <typename U>
		friend class Input::Path;

		public:
			template <typename U>
			explicit Component(Component<U> other);
		private:
			Component(const detail::ComponentImpl* impl);
	};

	//! \brief Input or output component that identifies a stored variable input (e.g. clicked).
	template <typename T>
	using VariableComponent = Component<std::shared_ptr<Variable<T>>>;

	//! \brief Input component that identifies an event input (e.g. scroll up).
	template <typename T>
	using InSignalComponent = Component<std::shared_ptr<InSignal<T>>>;

	inline std::string to_string(Component<void> obj)
	{
		return obj.GetId().ReverseDomainName;
	}

	template <typename T>
	inline Component<T>::Component(const detail::ComponentImpl* impl) :
		Component<void>(impl)
	{
	}

	template <typename T>
	template <typename U>
	inline Component<T>::Component(Component<U> other) :
		Component<void>(other.mImpl)
	{
		if (other.GetType() != typeid(T))
			throw std::logic_error("Wrong component type.");
	}

	inline bool Component<void>::operator==(const Component<void> &rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool Component<void>::operator!=(const Component<void> &rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t Component<void>::hash_code() const
	{
		return std::hash<decltype(mImpl)>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Aux::Input::Component<void>>
	{
		size_t operator()(Kros::Aux::Input::Component<void> obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Path.hpp"

#endif
