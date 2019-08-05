#ifndef Unicorn_Aux_Input_InputMethod_hpp
#define Unicorn_Aux_Input_InputMethod_hpp

#include <any>
#include <optional>
#include <unordered_map>

#include <boost/range/adaptor/map.hpp>

#include <Unicorn/Utils/Casts.hpp>

#include "Action.hpp"
#include "SimpleSignal.hpp"

namespace Unicorn::Aux::Input
{
	class InputMethod
	{
		public:
			using FieldKeys =
				decltype(std::declval<std::unordered_map<Action<void>, std::any>>() | boost::adaptors::map_keys);

			std::optional<std::reference_wrapper<const std::any>> TryAccess(Action<void> action) const;
			const std::any &Access(Action<void> action) const;

			template <typename T>
			std::optional<std::reference_wrapper<const T>> TryAccess(Action<T> action) const;

			template <typename T>
			const T &Access(Action<T> action) const;

			FieldKeys GetActions() const;
		protected:
			class InputMethodBuilder
			{
				friend InputMethod;

				public:
					// TODO: AddFields(ActionSet);

					template <typename T>
					InputMethodBuilder &AddFieldUnchecked(Action<void> path, T field) &;
					template <typename T>
					InputMethodBuilder &&AddFieldUnchecked(Action<void> path, T field) &&;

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

	template <typename T>
	inline InputMethod::InputMethodBuilder &InputMethod::InputMethodBuilder::AddFieldUnchecked(Action<void> action, T field) &
	{
		// TODO: Can this call AddFieldImpl(Action<void>, std::any field)?
		mFields.emplace(action, field);
		return *this;
	}

	template <typename T>
	inline InputMethod::InputMethodBuilder &&InputMethod::InputMethodBuilder::AddFieldUnchecked(Action<void> action, T field) &&
	{
		// TODO: Can this call AddFieldImpl(Action<void>, std::any field)?
		mFields.emplace(action, field);
		return std::move(*this);
	}

	template <typename A, typename F>
	inline InputMethod::InputMethodBuilder &InputMethod::InputMethodBuilder::AddField
	(
		Action<A> action, F field
	) &
	{
		// TODO: Can this call AddFieldUnchecked?
		mFields.emplace(action, Utils::implicit_cast<A>(field));
		return *this;
	}

	template <typename A, typename F>
	inline InputMethod::InputMethodBuilder &&InputMethod::InputMethodBuilder::AddField
	(
		Action<A> action, F field
	) &&
	{
		// TODO: Can this call AddFieldUnchecked?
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
