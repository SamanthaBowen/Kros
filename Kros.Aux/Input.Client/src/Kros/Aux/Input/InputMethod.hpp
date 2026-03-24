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

#ifndef Kros_Aux_Input_InputMethod_hpp
#define Kros_Aux_Input_InputMethod_hpp

#include <any>
#include <optional>
#include <unordered_map>

#include <boost/range/adaptor/map.hpp>

#include <Kros/Utils/Casts.hpp>

#include "Action.hpp"
#include "SimpleSignal.hpp"

namespace Kros::Aux::Input
{
	/*!
		\brief Represents a usage method with inputs and output that can be addressed by Actions.

		For example, accessing the value of a "text insert" Action of a text-related InputMethod
		could return an event that can be subscribed to to handle when the user intends to insert text.
	*/
	class InputMethod
	{
		public:
			using FieldKeys =
				decltype(std::declval<std::unordered_map<Action<void>, std::any>>() | boost::adaptors::map_keys);

			//! \brief Try to access the value within this InputMethod of the given Action.
			std::optional<std::reference_wrapper<const std::any>> TryAccess(Action<void> action) const;
			const std::any &Access(Action<void> action) const;

			//! \brief Try to access the value within this InputMethod of the given Action.
			template <typename T>
			std::optional<std::reference_wrapper<const T>> TryAccess(Action<T> action) const;

			//! \brief Access the value within this InputMethod of the given Action.
			template <typename T>
			const T &Access(Action<T> action) const;

			//! \brief Get all the Actions' values.
			FieldKeys GetActions() const;
		protected:
			//! \brief A mutable set of fields that will be used to build an InputMethod.
			class InputMethodBuilder
			{
				friend InputMethod;

				public:
					// TODO: AddFields(ActionSet);

					template <typename A, typename F>
					InputMethodBuilder &AddField(Action<A> action, F field) &;
					template <typename A, typename F>
					InputMethodBuilder &&AddField(Action<A> action, F field) &&;

					template <typename T>
					InputMethodBuilder &AddField(InSignalAction<T> action) &;
					template <typename T>
					InputMethodBuilder &&AddField(InSignalAction<T> action) &&;

					template <typename T>
					InputMethodBuilder &AddField(OutSignalAction<T> action) &;
					template <typename T>
					InputMethodBuilder &&AddField(OutSignalAction<T> action) &&;
				private:
					std::unordered_map<Action<void>, std::any> mFields;
			};

			InputMethod(InputMethodBuilder &&builder);

			template <typename T, typename A>
			T Access(Action<A> action);
		private:
			std::unordered_map<Action<void>, std::any> mFields;
	};

	template <typename T>
	inline std::optional<std::reference_wrapper<const T>> InputMethod::TryAccess(Action<T> action) const
	{
		if (const auto result = TryAccess(Action<void>(action)))
			return std::any_cast<const T &>(*result);
		else
			return std::nullopt;
	}

	template <typename T>
	inline const T &InputMethod::Access(Action<T> action) const
	{
		return std::any_cast<const T &>(Access(Action<void>(action)));
	}

	template <typename T, typename A>
	inline T InputMethod::Access(Action<A> action)
	{
		return Utils::smart_explicit_cast<T>(Access(action));
		//return T(Access(action));
	}

	template <typename A, typename F>
	inline InputMethod::InputMethodBuilder &InputMethod::InputMethodBuilder::AddField
	(
		Action<A> action, F field
	) &
	{
		mFields.emplace(action, Utils::implicit_cast<A>(field));
		return *this;
	}

	template <typename A, typename F>
	inline InputMethod::InputMethodBuilder &&InputMethod::InputMethodBuilder::AddField
	(
		Action<A> action, F field
	) &&
	{
		mFields.emplace(action, Utils::implicit_cast<A>(field));
		return std::move(*this);
	}

	template <typename T>
	inline InputMethod::InputMethodBuilder &InputMethod::InputMethodBuilder::AddField
	(InSignalAction<T> action) &
	{
		return AddField(action, std::make_shared<SimpleSignal<T>>());
	}

	template <typename T>
	inline InputMethod::InputMethodBuilder &&InputMethod::InputMethodBuilder::AddField
	(InSignalAction<T> action) &&
	{
		return std::move(*this).AddField(action, std::make_shared<SimpleSignal<T>>());
	}

	template <typename T>
	inline InputMethod::InputMethodBuilder &InputMethod::InputMethodBuilder::AddField
	(OutSignalAction<T> action) &
	{
		return AddField(action, std::make_shared<SimpleSignal<T>>());
	}

	template <typename T>
	inline InputMethod::InputMethodBuilder &&InputMethod::InputMethodBuilder::AddField
	(OutSignalAction<T> action) &&
	{
		return std::move(*this).AddField(action, std::make_shared<SimpleSignal<T>>());
	}
}

#endif
