#ifndef Unicorn_Xr_Widgets_Features_Sources_StorageSource_hpp
#define Unicorn_Xr_Widgets_Features_Sources_StorageSource_hpp

#include <stdexcept>
#include <type_traits>

#include <boost/signals2/connection.hpp>

#include "../Source.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
namespace Sources
{
	namespace detail
	{
		template <typename T>
		class StorageSourceBase :
			public Source<typename std::remove_const<T>::type>
		{
			protected:
				T mValue;
			public:
				StorageSourceBase() = default;

				StorageSourceBase(const T &value) :
					mValue(value)
				{
				}

				virtual ~StorageSourceBase() override = default;

				virtual bool CanGetValue() const override
				{
					return true;
				}

				virtual const typename std::remove_const<T>::type GetValue() const override
				{
					return mValue;
				}

				virtual const boost::optional<typename std::remove_const<T>::type> TryGetValue() const override
				{
					return mValue;
				}

				virtual bool CanSetValue() const override
				{
					return !std::is_const<T>::value;
				}
		};
	}

	/*!
		\return A Source that stores its own object to read from and write to.
	*/
	template <typename T>
	class StorageSource :
		public detail::StorageSourceBase<T>
	{
		private:
			using detail::StorageSourceBase<T>::mValue;
			typename Source<T>::ValueChangedEvent mValueChanged;
		public:
			StorageSource() = default;
			StorageSource(const StorageSource &other) = delete;
			StorageSource(StorageSource &&other) = delete;

			StorageSource(const T &value) :
				detail::StorageSourceBase<T>(value)
			{
			}

			virtual ~StorageSource() override = default;

			virtual void SetValue(const T &value) override
			{
				T oldValue = std::exchange(mValue, value);
				mValueChanged(oldValue, mValue);
			}

			virtual bool TrySetValue(const T &value) override
			{
				SetValue(value);
				return true;
			}

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override
			{
				return mValueChanged.connect(handler);
			}
	};

	template <typename T>
	class StorageSource<T const> :
		public detail::StorageSourceBase<T const>
	{
		public:
			StorageSource(const T &value) :
				detail::StorageSourceBase<T const>(value)
			{
			}

			virtual ~StorageSource() override = default;

			virtual void SetValue(const T &value) override
			{
				throw std::logic_error("StorageSources of const-type elements do not support SetValue.");
			}

			virtual bool TrySetValue(const T &value) override
			{
				return false;
			}

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override
			{
				return boost::signals2::connection();
			}
	};
}
}
}
}
}

#endif
