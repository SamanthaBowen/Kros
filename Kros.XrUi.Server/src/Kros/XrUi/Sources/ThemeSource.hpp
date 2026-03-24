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

#ifndef Kros_XrUi_Sources_ThemeSource_hpp
#define Kros_XrUi_Sources_ThemeSource_hpp

#include <functional>
#include <stdexcept>
#include <type_traits>

#include <boost/signals2/connection.hpp>

#include "Source.hpp"
#include "Kros/XrUi/Entity.hpp"

namespace Kros::XrUi::Sources
{
	//! \brief A Source that uses detail::Theme properties.
	template <typename T>
	class ThemeSource :
		public Source<T>
	{
		public:
			ThemeSource() = delete;
			ThemeSource(const ThemeSource &other) = delete;
			ThemeSource(ThemeSource &&other) = delete;

			template <typename ThemeDefaultValueGetter>
			ThemeSource(Entity *entity, ThemeDefaultValueGetter &&themeGetDefaultValue);

			virtual ~ThemeSource() override = default;

			virtual bool CanGetValue() const override;
			virtual const T GetValue() const override;
			virtual const std::optional<T> TryGetValue() const override;

			virtual bool CanSetValue() const override;
			virtual void SetValue(const T &value) override;
			virtual bool TrySetValue(const T &value) override;

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override;
		private:
			Entity *mEntity;
			T (XrUi::Theme::*mThemeGetDefaultValue)();
			boost::signals2::scoped_connection mEntityDestroyedConnection;
			boost::signals2::scoped_connection mThemeChangedConnection;
			
			boost::signals2::signal<void (const std::optional<T> &oldValueOpt, const std::optional<T> &newValueOpt)> mValueChanged;
	};

	template <typename T>
	template <typename ThemeDefaultValueGetter>
	inline ThemeSource<T>::ThemeSource(Entity *entity, ThemeDefaultValueGetter &&themeGetDefaultValue) :
		mThemeGetDefaultValue(std::forward<ThemeDefaultValueGetter>(themeGetDefaultValue))
	{
		// TODO: Is this even necessary? By the time the entity is destroyed, won't the signals be destroyed as well?
		mEntityDestroyedConnection =
			entity->AddDestroyedHandler
			(
				[this]()
				{
					mEntityDestroyedConnection.disconnect();
					mThemeChangedConnection.disconnect();
					mEntity = nullptr;
					// TODO: Previous Value
					mValueChanged(std::nullopt, std::nullopt);
				}
			);

		mThemeChangedConnection =
			entity->AddThemeChangedHandler
			(
				// TODO: In the future, ThemeChangeHandlers will take two parameters.
				[this, entity, themeGetDefaultValue]()
				{
					mValueChanged(std::nullopt, std::invoke(themeGetDefaultValue, *entity->GetTheme()));
				}
			);
	}

	template <typename T>
	inline bool ThemeDefaultSource<T>::CanGetValue() const
	{
		return (mEntity != nullptr) and (mEntity->GetTheme() != nullptr);
	}

	template <typename T>
	inline const T ThemeDefaultSource<T>::GetValue() const
	{
		return std::invoke(mThemeGetDefaultValue, *mEntity->GetTheme());
	}

	template <typename T>
	inline const std::optional<T> ThemeDefaultSource<T>::TryGetValue() const
	{
		if (const auto theme = mEntity ? mEntity->GetTheme() : nullptr)
			return std::invoke(mThemeGetDefaultValue, *theme);
	}

	template <typename T>
	inline bool ThemeDefaultSource<T>::CanSetValue() const
	{
		return false;
	}

	template <typename T>
	inline void ThemeDefaultSource<T>::SetValue(const T &value)
	{
		throw std::logic_error("This Source is read-only.");
	}

	template <typename T>
	inline bool ThemeDefaultSource<T>::TrySetValue(const T &value)
	{
		return false;
	}
	
	template <typename T>
	inline boost::signals2::connection ThemeDefaultSource<T>::AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler)
	{
		mValueChanged.connect(handler);
	}
}

#endif
