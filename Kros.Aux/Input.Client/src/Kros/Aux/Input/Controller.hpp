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

#ifndef Kros_Aux_Input_Controller_hpp
#define Kros_Aux_Input_Controller_hpp

#include <any>
#include <optional>
#include <unordered_map>

#include <Kros/Utils/Casts.hpp>

#include "Path.hpp"
#include "SimpleSignal.hpp"
#include "detail/Accessed.hpp"
#include "Variables/StorageVariable.hpp"

namespace Kros::Aux::Input
{
	/*!
		\brief Represents a user device with inputs and output that can be addressed with input Paths.

		For example, accessing from a keyboard Controller the value at the Path "Keyboard::LeftShift / Generic::Click"
		could return an observable variable that holds whether the Left Shift key is being clicked.
	*/
	class Controller
	{
		public:
			class ControllerBuilder;

			//! \brief Try to access the value within Controller at the given Path address.
			const std::any* TryAccess(const Path<void>& path) const;

			//! \brief Access the value within Controller at the given Path address.
			const std::any& Access(const Path<void>& path) const;

			//! \brief Try to access the value within Controller at the given Path address.
			template <typename T>
			const T* TryAccess(const Path<T>& path) const;

			//! \brief Access the value within Controller at the given Path address.
			template <typename T>
			const T& Access(const Path<T>& path) const;

			// To avoid the std::any overloads getting used.

			//! \brief Try to access the value within Controller at the given Component as a Path.
			template <typename T>
			const T* TryAccess(Component<T> path) const;

			//! \brief Access the value within Controller at the given Component as a Path.
			template <typename T>
			const T& Access(Component<T> path) const;
		protected:
			Controller(ControllerBuilder &&builder);

			template <typename T, typename P>
			T Access(const Path<P>& path);

			template <typename T, typename P>
			T Access(Component<P> path);
		private:
			std::unordered_map<Path<void>, detail::Accessed> mFields;
	};

	//! \brief A mutable set of fields that will be used to build a Controller.
	class Controller::ControllerBuilder
	{
		friend Controller;

		public:
			template <typename T>
			T& Access(const Path<T>& path);

			template <typename P, typename F>
			ControllerBuilder &AddField(const Path<P> &path, F field) &;
			template <typename P, typename F>
			ControllerBuilder &&AddField(const Path<P> &path, F field) &&;

			template <typename T>
			ControllerBuilder &AddField(const VariablePath<const T> &path, T defaultValue = T()) &;
			template <typename T>
			ControllerBuilder &&AddField(const VariablePath<const T> &path, T defaultValue = T()) &&;

			template <typename T>
			ControllerBuilder &AddField(const InSignalPath<T> &path) &;
			template <typename T>
			ControllerBuilder &&AddField(const InSignalPath<T> &path) &&;

			// To allow Component<T> to be used as a path.
			template <typename P, typename... Args>
			ControllerBuilder &AddField(Component<P> path, Args &&... args) &;
			template <typename P, typename... Args>
			ControllerBuilder &&AddField(Component<P> path, Args &&... args) &&;
		private:
			std::unordered_map<Path<void>, detail::Accessed> mFields;
	};

	template <typename T>
	inline const T* Controller::TryAccess(const Path<T>& path) const
	{
		if (const auto result = TryAccess(Path<void>(path)))
			return std::any_cast<const T>(result);
		else
			return nullptr;
	}

	template <typename T>
	inline const T& Controller::Access(const Path<T>& path) const
	{
		return std::any_cast<const T &>(Access(Path<void>(path)));
	}

	template <typename T>
	inline const T* Controller::TryAccess(Component<T> path) const
	{
		return TryAccess<T>(Path<T>(path));
	}

	template <typename T>
	inline const T& Controller::Access(Component<T> path) const
	{
		return Access<T>(Path<T>(path));
	}

	template <typename T, typename P>
	inline T Controller::Access(const Path<P>& path)
	{
		return Utils::smart_explicit_cast<T>(Access(path));
		//return T(Access(path));
	}

	template <typename T, typename P>
	inline T Controller::Access(Component<P> path)
	{
		return Access<T>(Path<P>(path));
	}

	template <typename P, typename F>
	inline Controller::ControllerBuilder &Controller::ControllerBuilder::AddField
	(
		const Path<P> &path, F field
	) &
	{
		// TODO: Can this call AddFieldImpl?
		mFields.emplace(path, Utils::implicit_cast<P>(field));
		return *this;
	}

	template <typename P, typename F>
	inline Controller::ControllerBuilder &&Controller::ControllerBuilder::AddField
	(
		const Path<P> &path, F field
	) &&
	{
		// TODO: Can this call AddFieldImpl?
		mFields.emplace(path, Utils::implicit_cast<P>(field));
		return std::move(*this);
	}

	template <typename T>
	inline Controller::ControllerBuilder &Controller::ControllerBuilder::AddField(const VariablePath<const T> &path, T defaultValue) &
	{
		return
			AddField(path, std::static_pointer_cast<Variable<const T>>(std::make_shared<Variables::StorageVariable<T>>(defaultValue)));
	}

	template <typename T>
	inline Controller::ControllerBuilder &&Controller::ControllerBuilder::AddField(const VariablePath<const T> &path, T defaultValue) &&
	{
		return
			std::move(*this).AddField(path, std::static_pointer_cast<Variable<const T>>(std::make_shared<Variables::StorageVariable<T>>(defaultValue)));
	}

	template <typename T>
	inline Controller::ControllerBuilder &Controller::ControllerBuilder::AddField(const InSignalPath<T> &path) &
	{
		return
			AddField(path, std::static_pointer_cast<InSignal<T>>(std::make_shared<SimpleSignal<T>>()));
	}

	template <typename T>
	inline Controller::ControllerBuilder &&Controller::ControllerBuilder::AddField(const InSignalPath<T> &path) &&
	{
		return
			std::move(*this).AddField(path, std::static_pointer_cast<InSignal<T>>(std::make_shared<SimpleSignal<T>>()));
	}

	template <typename P, typename... Args>
	Controller::ControllerBuilder &Controller::ControllerBuilder::AddField(Component<P> path, Args &&... args) &
	{
		return AddField(Path<P>(path), std::forward<Args>(args)...);
	}

	template <typename P, typename... Args>
	Controller::ControllerBuilder &&Controller::ControllerBuilder::AddField(Component<P> path, Args &&... args) &&
	{
		return std::move(*this).AddField(Path<P>(path), std::forward<Args>(args)...);
	}
}

#endif
