#ifndef Unicorn_Xr_Input_SourceState_hpp
#define Unicorn_Xr_Input_SourceState_hpp

#include <Unicorn/Aux/Input/State.hpp>

#include "Unicorn/Xr/Sources/Source.hpp"

namespace Unicorn::Xr::Input
{
	template <typename T>
	class SourceState;

	template <typename T>
	class SourceState final :
		public Aux::Input::State<T>
	{
		public:
			using ValueChangedEvent = typename boost::signals2::signal<void (const T &oldValue, const T &newValue)>;
			using ValueChangedHandler = typename ValueChangedEvent::slot_type;

			SourceState(std::shared_ptr<Sources::Source<T>> source);
			virtual ~SourceState() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;
			virtual void SetValue(const T &value) override final;

			const std::shared_ptr<Sources::Source<T>> &GetInnerSource();
		private:
			std::shared_ptr<Sources::Source<T>> mSource;
	};

	template <typename T>
	class SourceState<const T> final :
		public Aux::Input::State<const T>
	{
		public:
			using ValueChangedEvent = typename boost::signals2::signal<void (const T &oldValue, const T &newValue)>;
			using ValueChangedHandler = typename ValueChangedEvent::slot_type;

			SourceState(std::shared_ptr<Sources::Source<T>> source);
			virtual ~SourceState() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;
		private:
			std::shared_ptr<Sources::Source<T>> mSource;
	};

	template <typename T>
	inline SourceState<T>::SourceState(std::shared_ptr<Sources::Source<T>> source) :
		mSource(std::move(source))
	{
	}

	template <typename T>
	inline SourceState<const T>::SourceState(std::shared_ptr<Sources::Source<T>> source) :
		mSource(std::move(source))
	{
	}

	template <typename T>
	inline T SourceState<T>::GetValue() const
	{
		return mSource->GetValue();
	}

	template <typename T>
	inline T SourceState<const T>::GetValue() const
	{
		return mSource->GetValue();
	}

	template <typename T>
	inline void SourceState<T>::SetValue(const T &value)
	{
		mSource->SetValue(value);
	}

	template <typename T>
	inline boost::signals2::connection SourceState<T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return mSource->AddValueChangedHandler([handler { std::move(handler) }](auto &&o, auto &&n) { handler(*o, *n); });
	}

	template <typename T>
	inline boost::signals2::connection SourceState<const T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return mSource->AddValueChangedHandler([handler { std::move(handler) }](auto &&o, auto &&n) { handler(*o, *n); });
	}

	template <typename T>
	inline const std::shared_ptr<Sources::Source<T>> &SourceState<T>::GetInnerSource()
	{
		return mSource;
	}
}

#endif
