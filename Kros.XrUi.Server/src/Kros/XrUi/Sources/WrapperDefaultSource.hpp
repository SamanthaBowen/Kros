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

#ifndef Kros_XrUi_Sources_WrapperDefaultSource_hpp
#define Kros_XrUi_Sources_WrapperDefaultSource_hpp

#include <functional>
#include <stdexcept>
#include <type_traits>

#include <boost/signals2/connection.hpp>

#include "StorageSource.hpp"
#include "Kros/XrUi/Entity.hpp"

namespace Kros::XrUi::Sources
{
	/*!
		\brief Holds a Source that provides the default value, but can be overriden by setting a value.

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
