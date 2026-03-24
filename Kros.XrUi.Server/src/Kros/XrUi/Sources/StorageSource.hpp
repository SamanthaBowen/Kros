/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Sources_StorageSource_hpp
#define Kros_XrUi_Sources_StorageSource_hpp

#include <stdexcept>
#include <type_traits>

#include <boost/signals2/connection.hpp>

#include "Source.hpp"

namespace Kros::XrUi::Sources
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

				StorageSourceBase(const typename std::remove_const<T>::type &value) :
					mValue(value)
				{
				}

				StorageSourceBase(typename std::remove_const<T>::type &&value) :
					mValue(std::move(value))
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

				virtual const std::optional<typename std::remove_const<T>::type> TryGetValue() const override
				{
					return std::optional<typename std::remove_const<T>::type>(mValue);
				}

				virtual bool CanSetValue() const override
				{
					return !std::is_const<T>::value;
				}
		};
	}

	//! \brief A Source that stores its own object to read from and write to.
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

			StorageSource(T &&value) :
				detail::StorageSourceBase<T>(std::move(value))
			{
			}

			virtual ~StorageSource() override = default;

			virtual void SetValue(const T &value) override
			{
				T oldValue = std::exchange(mValue, value);
				mValueChanged(std::make_optional(oldValue), std::make_optional(mValue));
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

	//! \brief A readonly specialization of StorageSource with a const value type.
	template <typename T>
	class StorageSource<T const> :
		public detail::StorageSourceBase<T const>
	{
		public:
			StorageSource(const T &value) :
				detail::StorageSourceBase<T const>(value)
			{
			}

			StorageSource(T &&value) :
				detail::StorageSourceBase<T const>(std::move(value))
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

#endif
