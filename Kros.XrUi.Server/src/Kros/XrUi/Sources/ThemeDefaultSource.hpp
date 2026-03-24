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

#ifndef Kros_XrUi_Sources_ThemeDefaultSource_hpp
#define Kros_XrUi_Sources_ThemeDefaultSource_hpp

#include <functional>
#include <stdexcept>
#include <type_traits>

#include <boost/signals2/connection.hpp>

#include "StorageSource.hpp"
#include "Kros/XrUi/Entity.hpp"

namespace Kros::XrUi::Sources
{
	//! \brief Similar to DefaultedSource, but specialized for detail::Theme properties.
	template <typename T>
	class ThemeDefaultSource :
		public Source<T>
	{
		public:
			ThemeDefaultSource() = delete;
			ThemeDefaultSource(const ThemeDefaultSource &other) = delete;
			ThemeDefaultSource(ThemeDefaultSource &&other) = delete;

			template <typename ThemeDefaultValueGetter>
			ThemeDefaultSource(Entity *entity, ThemeDefaultValueGetter &&themeGetDefaultValue);

			virtual ~ThemeDefaultSource() override = default;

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
			boost::signals2::scoped_connection mEntityDestroyedConnection;
			boost::signals2::scoped_connection mThemeChangedConnection;
	};

	template <typename T>
	template <typename ThemeDefaultValueGetter>
	inline ThemeDefaultSource<T>::ThemeDefaultSource(Entity *entity, ThemeDefaultValueGetter &&themeGetDefaultValue)
	{
		// TODO: Is this even necessary? By the time the entity is destroyed, won't the signals be destroyed as well?
		mEntityDestroyedConnection =
			entity->AddDestroyedHandler
			(
				[this]()
				{
					mEntityDestroyedConnection.disconnect();
					mThemeChangedConnection.disconnect();
				}
			);

		mThemeChangedConnection =
			entity->AddThemeChangedHandler
			(
				// TODO: In the future, ThemeChangeHandlers will take two parameters.
				[this, entity, themeGetDefaultValue]()
				{
					mInner.SetValue(std::invoke(themeGetDefaultValue, *entity->GetTheme()));
				}
			);

		mInner.SetValue(std::invoke(themeGetDefaultValue, *entity->GetTheme()));
	}

	template <typename T>
	inline bool ThemeDefaultSource<T>::CanGetValue() const
	{
		return mInner.CanGetValue();
	}

	template <typename T>
	inline const T ThemeDefaultSource<T>::GetValue() const
	{
		return mInner.GetValue();
	}

	template <typename T>
	inline const std::optional<T> ThemeDefaultSource<T>::TryGetValue() const
	{
		return mInner.TryGetValue();
	}

	template <typename T>
	inline bool ThemeDefaultSource<T>::CanSetValue() const
	{
		return mInner.CanSetValue();
	}

	template <typename T>
	inline void ThemeDefaultSource<T>::SetValue(const T &value)
	{
		mThemeChangedConnection.disconnect();
		return mInner.SetValue(value);
	}

	template <typename T>
	inline bool ThemeDefaultSource<T>::TrySetValue(const T &value)
	{
		mThemeChangedConnection.disconnect();
		mInner.SetValue(value);
		return true;
	}
}

#endif
