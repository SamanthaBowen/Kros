#ifndef Unicorn_Xr_Sources_FallbackedSource_hpp
#define Unicorn_Xr_Sources_FallbackedSource_hpp

#include "Source.hpp"

namespace Unicorn::Xr::Sources
{
	//! \brief Holds a Source that provides a fallback value when the Source can not be read.
	template <typename T>
	class FallbackedSource :
		public Source<T>
	{
		public:
			FallbackedSource() = delete;
			FallbackedSource(const FallbackedSource &other) = default;
			FallbackedSource(FallbackedSource &&other) = default;

			FallbackedSource(std::shared_ptr<Source<T>> mainSource, T fallbackValue);

			virtual ~FallbackedSource() override = default;

			virtual bool CanGetValue() const override;
			virtual const T GetValue() const override;
			virtual const std::optional<T> TryGetValue() const override;

			virtual bool CanSetValue() const override;
			virtual void SetValue(const T &value) override;
			virtual bool TrySetValue(const T &value) override;

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override;
		private:
			std::shared_ptr<Source<T>> mMainSource;
			T mFallbackValue;
	};

	template <typename T>
	inline FallbackedSource<T>::FallbackedSource(std::shared_ptr<Source<T>> mainSource, T fallbackValue) :
		mMainSource(std::move(mainSource)),
		mFallbackValue(std::move(fallbackValue))
	{
	}

	template <typename T>
	inline bool FallbackedSource<T>::CanGetValue() const
	{
		return true;
	}

	template <typename T>
	inline const T FallbackedSource<T>::GetValue() const
	{
		return mMainSource->TryGetValue().value_or(mFallbackValue);
	}

	template <typename T>
	inline const std::optional<T> FallbackedSource<T>::TryGetValue() const
	{
		return GetValue();
	}

	template <typename T>
	inline bool FallbackedSource<T>::CanSetValue() const
	{
		return mMainSource->CanSetValue();
	}

	template <typename T>
	inline void FallbackedSource<T>::SetValue(const T &value)
	{
		return mMainSource->SetValue(value);
	}

	template <typename T>
	inline bool FallbackedSource<T>::TrySetValue(const T &value)
	{
		return mMainSource->TrySetValue(value);
	}

	template <typename T>
	boost::signals2::connection FallbackedSource<T>::AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler)
	{
		return
			mMainSource->AddValueChangedHandler
			(
				[this, handler](const auto &o, const auto &n)
				{
					handler(o.value_or(mFallbackValue), n.value_or(mFallbackValue));
				}
			);
	}
}

#endif
