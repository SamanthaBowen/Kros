#ifndef Unicorn_Xr_Sources_DefaultedSource_hpp
#define Unicorn_Xr_Sources_DefaultedSource_hpp

#include <boost/signals2/connection.hpp>

#include "Source.hpp"
#include "StorageSource.hpp"

namespace Unicorn::Xr::Sources
{
	/*!
		\return Holds a Source that provides the default value, but can be overriden by setting a value.
	*/
	template <typename T>
	class DefaultedSource :
		public Source<T>
	{
		public:
			DefaultedSource() = delete;
			DefaultedSource(const DefaultedSource &other) = delete;
			DefaultedSource(DefaultedSource &&other) = delete;

			DefaultedSource(std::shared_ptr<Source<T>> defaultSource);

			virtual ~DefaultedSource() override = default;

			virtual bool CanGetValue() const override;
			virtual const T GetValue() const override;
			virtual const std::optional<T> TryGetValue() const override;

			virtual bool CanSetValue() const override;
			virtual void SetValue(const T &value) override;
			virtual bool TrySetValue(const T &value) override;

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override
			{
				return mInner.AddValueChangedHandler(handler);
			}
		private:
			StorageSource<T> mInner;
			std::shared_ptr<Source<T>> mDefault;
			boost::signals2::scoped_connection mDefaultChangedConnection;
	};

	template <typename T>
	inline DefaultedSource<T>::DefaultedSource(std::shared_ptr<Source<T>> defaultSource) :
		mDefault(std::move(defaultSource))
	{
		mDefaultChangedConnection =
			mDefault->AddValueChangedHandler
			(
				[this](const auto oldValueOpt, const auto newValueOpt)
				{
					if (newValueOpt)
						mInner.SetValue(*newValueOpt);
				}
			);
		
		mInner.SetValue(mDefault->GetValue());
	}

	template <typename T>
	inline bool DefaultedSource<T>::CanGetValue() const
	{
		return mInner.CanGetValue();
	}

	template <typename T>
	inline const T DefaultedSource<T>::GetValue() const
	{
		return mInner.GetValue();
	}

	template <typename T>
	inline const std::optional<T> DefaultedSource<T>::TryGetValue() const
	{
		return mInner.TryGetValue();
	}

	template <typename T>
	inline bool DefaultedSource<T>::CanSetValue() const
	{
		return mInner.CanSetValue();
	}

	template <typename T>
	inline void DefaultedSource<T>::SetValue(const T &value)
	{
		mDefaultChangedConnection.disconnect();
		mDefault = nullptr;
		return mInner.SetValue(value);
	}

	template <typename T>
	inline bool DefaultedSource<T>::TrySetValue(const T &value)
	{
		mDefaultChangedConnection.disconnect();
		mDefault = nullptr;
		mInner.SetValue(value);
		return true;
	}
}

#endif
