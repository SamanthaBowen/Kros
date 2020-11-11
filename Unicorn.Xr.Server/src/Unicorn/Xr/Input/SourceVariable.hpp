#ifndef Unicorn_Xr_Input_SourceVariable_hpp
#define Unicorn_Xr_Input_SourceVariable_hpp

#include <Unicorn/Aux/Input/Variable.hpp>

#include "Unicorn/Xr/Sources/Source.hpp"

namespace Unicorn::Xr::Input
{
	/*!
		\brief Aux::Input::Variable implemented using a Xr::Sources::Source.
	*/
	template <typename T>
	class SourceVariable;

	template <typename T>
	class SourceVariable final :
		public Aux::Input::Variable<T>
	{
		public:
			using ValueChangedEvent = typename boost::signals2::signal<void (const T &oldValue, const T &newValue)>;
			using ValueChangedHandler = typename ValueChangedEvent::slot_type;

			SourceVariable(std::shared_ptr<Sources::Source<T>> source);
			virtual ~SourceVariable() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;
			virtual void SetValue(const T &value) override final;

			const std::shared_ptr<Sources::Source<T>> &GetInnerSource();
		private:
			std::shared_ptr<Sources::Source<T>> mSource;
	};

	template <typename T>
	class SourceVariable<const T> final :
		public Aux::Input::Variable<const T>
	{
		public:
			using ValueChangedEvent = typename boost::signals2::signal<void (const T &oldValue, const T &newValue)>;
			using ValueChangedHandler = typename ValueChangedEvent::slot_type;

			SourceVariable(std::shared_ptr<Sources::Source<T>> source);
			virtual ~SourceVariable() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;
		private:
			std::shared_ptr<Sources::Source<T>> mSource;
	};

	template <typename T>
	inline SourceVariable<T>::SourceVariable(std::shared_ptr<Sources::Source<T>> source) :
		mSource(std::move(source))
	{
	}

	template <typename T>
	inline SourceVariable<const T>::SourceVariable(std::shared_ptr<Sources::Source<T>> source) :
		mSource(std::move(source))
	{
	}

	template <typename T>
	inline T SourceVariable<T>::GetValue() const
	{
		return mSource->GetValue();
	}

	template <typename T>
	inline T SourceVariable<const T>::GetValue() const
	{
		return mSource->GetValue();
	}

	template <typename T>
	inline void SourceVariable<T>::SetValue(const T &value)
	{
		mSource->SetValue(value);
	}

	template <typename T>
	inline boost::signals2::connection SourceVariable<T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return mSource->AddValueChangedHandler([handler { std::move(handler) }](auto &&o, auto &&n) { handler(*o, *n); });
	}

	template <typename T>
	inline boost::signals2::connection SourceVariable<const T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return mSource->AddValueChangedHandler([handler { std::move(handler) }](auto &&o, auto &&n) { handler(*o, *n); });
	}

	template <typename T>
	inline const std::shared_ptr<Sources::Source<T>> &SourceVariable<T>::GetInnerSource()
	{
		return mSource;
	}
}

#endif
