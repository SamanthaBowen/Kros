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

#ifndef Kros_XrUi_Widgets_Features_Feature_hpp
#define Kros_XrUi_Widgets_Features_Feature_hpp

#include <memory>
#include <string>

#include <boost/signals2/signal.hpp>
#include <boost/signals2/connection.hpp>

#include <Kros/Aux/Editing/UndoRedoHistory.hpp>

#include "Kros/XrUi/Sources/AdapterSource.hpp"
#include "Kros/XrUi/Sources/StorageSource.hpp"
#include "Kros/XrUi/Sources/WrapperSource.hpp"

#include "FeatureBase.hpp"

namespace Kros::XrUi::Widgets::Features
{
	/*!
		\brief A base class of Widgets that are bound to data or a function via a Source.

		A base class of Widgets that are bound to data or a function via a Source.
		This allows quick development of UI applications.

		\tparam T The type of object to bind to.
	*/
	template <typename T>
	class Feature :
		public FeatureBase
	{
		private:
			Sources::WrapperSource<T> mWrapperSource;
			boost::signals2::scoped_connection mSourceChangedConnection;
			boost::signals2::scoped_connection mValueChangedConnection;
		public:
			Feature(Utils::Text::utf8 name);
			Feature(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<T>> source);
			Feature(Utils::Text::utf8 name, const T &value);

			virtual ~Feature() = default;

			//! \brief Get the Source that represents an object location to read or write.
			std::shared_ptr<Sources::Source<T>> GetSource() const
			{
				return mWrapperSource.GetInnerSource();
			}

			//! \brief Set the Source that represents an object location to read or write.
			void SetSource(std::shared_ptr<Sources::Source<T>> source)
			{
				mWrapperSource.SetInnerSource(source);
			}

			template <typename Func>
			boost::signals2::connection AddSourceChangedHandler(Func &&func) { return mWrapperSource.AddInnerSourceChangedHandler(func); }
			template <typename Func>
			void RemoveSourceChangedHandler(Func &&func) { mWrapperSource.RemoveInnerSourceChangedHandler(func); }

			bool CanGetValue() const;

			//! \brief Get the current value of the binded Source.
			const T GetValue() const;

			/*!
				\brief Try to get the current value of the binded Source.

				\return If able to read, the current value of the binded Source. Otherwise, an empty optional.
			*/
			const std::optional<T> TryGetValue() const;

			bool CanSetValue() const;

			//! \brief Set the current value of the binded Source.
			void SetValue(const T &value);

			//! \param handler A function object with signiture `void (const std::optional<T>& oldValue, const std::optional<T>& newValue)`.
			template <typename Handler>
			boost::signals2::connection AddValueChangedHandler(Handler &&handler);

			template <typename Handler>
			void RemoveValueChangedHandler(Handler &&handler);
		protected:
			Sources::WrapperSource<T> *GetWrapperSource()
			{
				return &mWrapperSource;
			}

			const Sources::WrapperSource<T> *GetWrapperSource() const
			{
				return &mWrapperSource;
			}

			virtual void HandleValueChanged(const std::optional<T> &oldValue, const std::optional<T> &newValue)
			{
			}
	};

	template <typename T>
	inline Feature<T>::Feature(Utils::Text::utf8 name) :
		Feature(std::move(name), std::make_shared<Sources::StorageSource<T>>())
	{
	}

	template <typename T>
	inline Feature<T>::Feature(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<T>> source) :
		FeatureBase(std::move(name)),
		mWrapperSource(std::move(source))
	{
		mSourceChangedConnection =
			mWrapperSource.AddInnerSourceChangedHandler
			(
				[this](auto &&o, auto &&n)
				{
					// Invalidate the Undo&Redo History.
					if (mUndoRedoHistory)
						mUndoRedoHistory->Clear();
				}
			);

		mValueChangedConnection =
			mWrapperSource.AddValueChangedHandler
			(
				[this](auto &&o, auto &&n)
				{
					HandleValueChanged(o, n);
				}
			);
	}

	template <typename T>
	inline Feature<T>::Feature(Utils::Text::utf8 name, const T &value) :
		Feature(std::move(name), std::make_shared<Sources::StorageSource<T>>(value))
	{
	}

	template <typename T>
	inline bool Feature<T>::CanGetValue() const
	{
		return mWrapperSource.CanGetValue();
	}

	template <typename T>
	inline const T Feature<T>::GetValue() const
	{
		return mWrapperSource.GetValue();
	}

	template <typename T>
	inline const std::optional<T> Feature<T>::TryGetValue() const
	{
		return mWrapperSource.TryGetValue();
	}

	template <typename T>
	inline bool Feature<T>::CanSetValue() const
	{
		return mWrapperSource.CanSetValue();
	}

	template <typename T>
	inline void Feature<T>::SetValue(const T &value)
	{
		// TODO: Push SetValue Delta to Undo&Redo History.

		mWrapperSource.SetValue(value);
	}

	template <typename T>
	template <typename Handler>
	inline boost::signals2::connection Feature<T>::AddValueChangedHandler(Handler &&handler)
	{
		return mWrapperSource.AddValueChangedHandler(std::forward<Handler>(handler));
	}

	template <typename T>
	template <typename Handler>
	inline void Feature<T>::RemoveValueChangedHandler(Handler &&handler)
	{
		mWrapperSource.RemoveValueChangedHandler(std::forward<Handler>(handler));
	}
}

#endif
