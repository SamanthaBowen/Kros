#ifndef Unicorn_Xr_Sources_WrapperDefaultSource_hpp
#define Unicorn_Xr_Sources_WrapperDefaultSource_hpp

#include <functional>
#include <stdexcept>
#include <type_traits>

#include <boost/signals2/connection.hpp>

#include "StorageSource.hpp"
#include "Unicorn/Xr/Entity.hpp"

namespace Unicorn::Xr::Sources
{
	/*!
		\return Holds a Source that provides the default value, but can be overriden by setting a value.

		Seems to be practically identical to DefaultedSource.
	*/
	template <typename T>
	class WrapperDefaultSource :
		public Source<T>
	{
		public:
			WrapperDefaultSource() = delete;
			WrapperDefaultSource(const WrapperDefaultSource &other) = delete;
			WrapperDefaultSource(WrapperDefaultSource &&other) = delete;

			WrapperDefaultSource(std::shared_ptr<Source<T>> innerSource);

			virtual ~WrapperDefaultSource() override = default;

			virtual bool CanGetValue() const override;
			virtual const T GetValue() const override;
			virtual const std::optional<T> TryGetValue() const override;

			virtual bool CanSetValue() const override;
			virtual void SetValue(const T &value) override;
			virtual bool TrySetValue(const T &value) override;

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override
			{
				return mStorage.AddValueChangedHandler(handler);
			}
		private:
			StorageSource<T> mStorage;
			std::shared_ptr<Source<T>> mInnerSource;
			boost::signals2::scoped_connection mValueChangedConnection;
	};

	template <typename T>
	inline WrapperDefaultSource<T>::WrapperDefaultSource(std::shared_ptr<Source<T>> innerSource) :
		mInnerSource(std::move(innerSource))
	{
		mValueChangedConnection =
			mInnerSource->AddValueChangedHandler
			(
				[this](const auto &oldValueOpt, const auto &newValueOpt)
				{
					mStorage.SetValue(*newValueOpt);
				}
			);

		mStorage.SetValue(mInnerSource->GetValue());
	}

	template <typename T>
	inline bool WrapperDefaultSource<T>::CanGetValue() const
	{
		return mStorage.CanGetValue();
	}

	template <typename T>
	inline const T WrapperDefaultSource<T>::GetValue() const
	{
		return mStorage.GetValue();
	}

	template <typename T>
	inline const std::optional<T> WrapperDefaultSource<T>::TryGetValue() const
	{
		return mStorage.TryGetValue();
	}

	template <typename T>
	inline bool WrapperDefaultSource<T>::CanSetValue() const
	{
		return mStorage.CanSetValue();
	}

	template <typename T>
	inline void WrapperDefaultSource<T>::SetValue(const T &value)
	{
		mInnerSource = nullptr;
		mValueChangedConnection.disconnect();
		mStorage.SetValue(value);
	}

	template <typename T>
	inline bool WrapperDefaultSource<T>::TrySetValue(const T &value)
	{
		mInnerSource = nullptr;
		mValueChangedConnection.disconnect();
		mStorage.SetValue(value);
		return true;
	}
}

#endif
