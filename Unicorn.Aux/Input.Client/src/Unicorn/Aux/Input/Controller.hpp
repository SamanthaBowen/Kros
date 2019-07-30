#ifndef Unicorn_Aux_Input_Controller_hpp
#define Unicorn_Aux_Input_Controller_hpp

#include <any>
#include <unordered_map>

#include "Path.hpp"
#include "StorageVariable.hpp"
#include "SimpleSignal.hpp"

namespace Unicorn::Aux::Input
{
	class Controller
	{
		public:
			const std::any &Access(const Path<void> &path) const;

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

	namespace detail
	{
		template <typename T>
		inline T implicit_cast(T obj)
		{
			return obj;
		}

		template <typename T>
		struct AccessCaster
		{
			constexpr AccessCaster() = default;

			template <typename U>
			constexpr T operator()(U &&obj)
			{
				return T(std::forward<U>(obj));
			}
		};

		template <typename T>
		struct AccessCaster<std::shared_ptr<T>>
		{
			constexpr AccessCaster() = default;

			template <typename U>
			constexpr std::shared_ptr<T> operator()(const std::shared_ptr<U> &obj)
			{
				return std::dynamic_pointer_cast<T>(obj);
			}

			template <typename U>
			constexpr std::shared_ptr<T> operator()(std::shared_ptr<U> &&obj)
			{
				return std::dynamic_pointer_cast<T>(std::move(obj));
			}
		};
	}

	template <typename T>
	inline const T &Controller::Access(const Path<T> &path) const
	{
		return std::any_cast<const T &>(Access(Path<void>(path)));
	}

	template <typename T, typename P>
	inline T Controller::Access(const Path<P> &path)
	{
		return detail::AccessCaster<T>()(Access(path));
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
		mFields.emplace(path, detail::implicit_cast<P>(field));
		return *this;
	}

	template <typename P, typename F>
	inline Controller::ControllerBuilder &&Controller::ControllerBuilder::AddField
	(
		const Path<P> &path, F field
	) &&
	{
		// TODO: Can this call AddFieldUnchecked?
		mFields.emplace(path, detail::implicit_cast<P>(field));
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
