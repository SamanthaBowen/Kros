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

#ifndef Kros_XrUi_Sources_PropertySource_hpp
#define Kros_XrUi_Sources_PropertySource_hpp

#include <functional>

#include "Source.hpp"

namespace Kros::XrUi::Sources
{
	//! \brief A Source that contains functions to handle reading and writing.
	template <typename T>
	class PropertySource :
		public Source<T>
	{
		private:
			using PropertyValueChangedEvent = typename boost::signals2::signal<void (const T &oldValue, const T &newValue)>;
			using PropertyValueChangedHandler = typename PropertyValueChangedEvent::slot_type;
		public:
			using ValueChangedHandler = PropertyValueChangedHandler;

			template <typename TGet, typename TSet, typename TAddValueHandler>
			PropertySource(TGet &&get, TSet &&set, TAddValueHandler &&addValueHandler);

			template <typename TGet, typename TSet>
			PropertySource(TGet &&get, TSet &&set, std::nullptr_t addValueHandler);

			virtual ~PropertySource() override = default;

			virtual bool CanGetValue() const override;
			virtual const T GetValue() const override;
			virtual const std::optional<T> TryGetValue() const override;
			virtual bool CanSetValue() const override;
			virtual void SetValue(const T &value) override;
			virtual bool TrySetValue(const T &value) override;
			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override;
		private:
			std::function<T()> mGet;
			std::function<void(const T &value)> mSet;
			typename std::function<boost::signals2::connection(const PropertyValueChangedHandler &handler)> mAddValueChangedHandler;
	};

	template <typename T>
	template <typename TGet, typename TSet, typename TAddValueHandler>
	inline PropertySource<T>::PropertySource(TGet &&get, TSet &&set, TAddValueHandler &&addValueHandler) :
		mGet(get),
		mSet(set),
		mAddValueChangedHandler(addValueHandler)
	{
	}

	template <typename T>
	template <typename TGet, typename TSet>
	inline PropertySource<T>::PropertySource(TGet &&get, TSet &&set, std::nullptr_t addValueHandler) :
		mGet(get),
		mSet(set),
		mAddValueChangedHandler([](const PropertyValueChangedHandler &h) { return boost::signals2::connection(); })
	{
	}

	template <typename T>
	inline bool PropertySource<T>::CanGetValue() const
	{
		return bool(mGet);
	}

	template <typename T>
	inline const T PropertySource<T>::GetValue() const
	{
		return mGet();
	}

	template <typename T>
	inline const std::optional<T> PropertySource<T>::TryGetValue() const
	{
		if (mGet)
			return mGet();
		else
			return std::nullopt;
	}

	template <typename T>
	inline bool PropertySource<T>::CanSetValue() const
	{
		return bool(mSet);
	}

	template <typename T>
	inline void PropertySource<T>::SetValue(const T &value)
	{
		mSet(value);
	}

	template <typename T>
	inline bool PropertySource<T>::TrySetValue(const T &value)
	{
		if (mSet)
		{
			mSet(value);
			return true;
		}
		else
			return false;
	}

	template <typename T>
	inline boost::signals2::connection PropertySource<T>::AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler)
	{
		return mAddValueChangedHandler([handler](const T &o, const T &n) { handler(o, n); });
	}
}

#endif
