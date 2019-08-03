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
	class Controller
	{
		public:
			std::optional<std::reference_wrapper<const std::any>> TryAccess(const Path<void> &path) const;
			const std::any &Access(const Path<void> &path) const;

			template <typename T>
			std::optional<std::reference_wrapper<const T>> TryAccess(const Path<T> &path) const;

			template <typename T>
			const T &Access(const Path<T> &path) const;
		protected:
			class ControllerBuilder
			{
				friend Controller;

				public:
					template <typename T>
					ControllerBuilder &AddFieldUnchecked(const Path<void> &path, T field) &;
					template <typename T>
					ControllerBuilder &&AddFieldUnchecked(const Path<void> &path, T field) &&;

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
				private:
					std::unordered_map<Path<void>, std::any> mFields;
			};

			Controller(ControllerBuilder &&builder);

			template <typename T, typename P>
			T Access(const Path<P> &path);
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

	template <typename T, typename P>
	inline T Controller::Access(const Path<P> &path)
	{
		return Utils::smart_explicit_cast<T>(Access(path));
		//return T(Access(path));
	}

	template <typename T>
	inline Controller::ControllerBuilder &Controller::ControllerBuilder::AddFieldUnchecked(const Path<void> &path, T field) &
	{
		// TODO: Can this call AddFieldImpl(const Path<void> &, std::any field)?
		mFields.emplace(path, field);
		return *this;
	}

	template <typename T>
	inline Controller::ControllerBuilder &&Controller::ControllerBuilder::AddFieldUnchecked(const Path<void> &path, T field) &&
	{
		// TODO: Can this call AddFieldImpl(const Path<void> &, std::any field)?
		mFields.emplace(path, field);
		return std::move(*this);
	}

	template <typename P, typename F>
	inline Controller::ControllerBuilder &Controller::ControllerBuilder::AddField
	(
		const Path<P> &path, F field
	) &
	{
		// TODO: Can this call AddFieldUnchecked?
		mFields.emplace(path, Utils::implicit_cast<P>(field));
		return *this;
	}

	template <typename P, typename F>
	inline Controller::ControllerBuilder &&Controller::ControllerBuilder::AddField
	(
		const Path<P> &path, F field
	) &&
	{
		// TODO: Can this call AddFieldUnchecked?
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
}

#endif
