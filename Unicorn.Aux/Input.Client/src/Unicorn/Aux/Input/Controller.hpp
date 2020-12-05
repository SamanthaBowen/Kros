#ifndef Unicorn_Aux_Input_Controller_hpp
#define Unicorn_Aux_Input_Controller_hpp

#include <any>
#include <optional>
#include <unordered_map>

#include <Unicorn/Utils/Casts.hpp>

#include "Path.hpp"
#include "StorageVariable.hpp"
#include "SimpleSignal.hpp"

namespace Unicorn::Aux::Input
{
	/*!
		\brief Represents a user device with inputs and output that can be addressed with input Paths.

		For example, accessing from a keyboard Controller the value at the Path "Keyboard::LeftShift / Generic::Click"
		could return an observable variable that holds whether the Left Shift key is being clicked.
	*/
	class Controller
	{
		public:
			//! \brief Try to access the value within Controller at the given Path address.
			std::optional<std::reference_wrapper<const std::any>> TryAccess(const Path<void> &path) const;

			//! \brief Access the value within Controller at the given Path address.
			const std::any &Access(const Path<void> &path) const;

			//! \brief Try to access the value within Controller at the given Path address.
			template <typename T>
			std::optional<std::reference_wrapper<const T>> TryAccess(const Path<T> &path) const;

			//! \brief Access the value within Controller at the given Path address.
			template <typename T>
			const T &Access(const Path<T> &path) const;

			// To avoid the std::any overloads getting used.

			//! \brief Try to access the value within Controller at the given Component as a Path.
			template <typename T>
			std::optional<std::reference_wrapper<const T>> TryAccess(Component<T> path) const;

			//! \brief Access the value within Controller at the given Component as a Path.
			template <typename T>
			const T &Access(Component<T> path) const;
		protected:
			//! \brief A mutable set of fields that will be used to build a Controller.
			class ControllerBuilder
			{
				friend Controller;

				public:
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
					std::unordered_map<Path<void>, std::any> mFields;
			};

			Controller(ControllerBuilder &&builder);

			template <typename T, typename P>
			T Access(const Path<P> &path);

			template <typename T, typename P>
			T Access(Component<P> path);
		private:
			std::unordered_map<Path<void>, std::any> mFields;
	};

	template <typename T>
	inline std::optional<std::reference_wrapper<const T>> Controller::TryAccess(const Path<T> &path) const
	{
		if (const auto result = TryAccess(Path<void>(path)))
			return std::any_cast<const T &>(*result);
		else
			return std::nullopt;
	}

	template <typename T>
	inline const T &Controller::Access(const Path<T> &path) const
	{
		return std::any_cast<const T &>(Access(Path<void>(path)));
	}

	template <typename T>
	inline std::optional<std::reference_wrapper<const T>> Controller::TryAccess(Component<T> path) const
	{
		return TryAccess<T>(Path<T>(path));
	}

	template <typename T>
	inline const T &Controller::Access(Component<T> path) const
	{
		return Access<T>(Path<T>(path));
	}

	template <typename T, typename P>
	inline T Controller::Access(const Path<P> &path)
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
			AddField(path, std::static_pointer_cast<Variable<const T>>(std::make_shared<StorageVariable<T>>(defaultValue)));
	}

	template <typename T>
	inline Controller::ControllerBuilder &&Controller::ControllerBuilder::AddField(const VariablePath<const T> &path, T defaultValue) &&
	{
		return
			std::move(*this).AddField(path, std::static_pointer_cast<Variable<const T>>(std::make_shared<StorageVariable<T>>(defaultValue)));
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
