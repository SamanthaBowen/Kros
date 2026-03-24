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

#ifndef Kros_XrUi_Sources_WrapperSource_hpp
#define Kros_XrUi_Sources_WrapperSource_hpp

#include <functional>

#include "Source.hpp"
#include "AdapterSource.hpp"
#include "StorageSource.hpp"

namespace Kros::XrUi::Sources
{
	// TODO: If this violates the conditions of a normal source, perhaps it shouldn't inherit Source?
	//! \brief Wraps an inner Source that can be changed at runtime.
	template <typename T>
	class WrapperSource :
		public Source<T>
	{
		private:
			std::shared_ptr<Source<T>> mInnerSource;
			boost::signals2::scoped_connection mInnerValueChangedConnection;
			boost::signals2::signal<void (const std::shared_ptr<Source<T>> &oldSource, const std::shared_ptr<Source<T>> &newSource)> mInnerSourceChanged;
			typename Source<T>::ValueChangedEvent mValueChanged;
		public:
			WrapperSource() = delete;

			template <typename S>
			WrapperSource(const std::shared_ptr<S> &inner)
			{
				SetInnerSource(inner);
			}

			WrapperSource(const T &value)
			{
				SetInnerSource(std::make_shared<StorageSource<T>>(value));
			}

			virtual ~WrapperSource() override = default;

			virtual bool CanGetValue() const override
			{
				if (mInnerSource)
					return mInnerSource->CanGetValue();
				else
					return false;
			}

			virtual const T GetValue() const override
			{
				return mInnerSource->GetValue();
			}

			virtual const std::optional<T> TryGetValue() const override
			{
				if (mInnerSource)
					return mInnerSource->TryGetValue();
				else
					return std::nullopt;
			}

			virtual bool CanSetValue() const override
			{
				if (mInnerSource)
					return mInnerSource->CanSetValue();
				else
					return false;
			}

			virtual void SetValue(const T &value) override
			{
				mInnerSource->SetValue(value);
			}

			virtual bool TrySetValue(const T &value) override
			{
				if (mInnerSource)
					return mInnerSource->TrySetValue(value);
				else
					return false;
			}

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override
			{
				return mValueChanged.connect(handler);
			}

			std::shared_ptr<Source<T>> GetInnerSource() const
			{
				return mInnerSource;
			}

			// TODO: Overload that accepts shared_ptr<const Source<T>> and wraps accordingly?
			void SetInnerSource(const std::shared_ptr<Source<T>> &inner)
			{
				auto oldSource = std::exchange(mInnerSource, inner);

				mInnerValueChangedConnection.disconnect();

				if (mInnerSource)
				{
					mInnerValueChangedConnection =
						mInnerSource->AddValueChangedHandler
						(
							[this](const std::optional<T> &oldValue, const std::optional<T> &newValue)
							{
								mValueChanged(oldValue, newValue);
							}
						);
				}

				mInnerSourceChanged(oldSource, inner);

				std::optional<T> oldValueOpt = (oldSource && oldSource->CanGetValue()) ? std::optional<T>(oldSource->GetValue()) : std::nullopt;
				std::optional<T> newValueOpt = (mInnerSource && mInnerSource->CanGetValue()) ? std::optional<T>(mInnerSource->GetValue()) : std::nullopt;

				mValueChanged(oldValueOpt, newValueOpt);
			}

			template <typename U>
			void SetInnerSource(const std::shared_ptr<Source<U>> &inner)
			{
				SetInnerSource(std::make_shared<AdapterSource<T>>(inner));
			}

			template <typename S>
			void SetInnerSource(const std::shared_ptr<S> &inner)
			{
				SetInnerSource(std::shared_ptr<Source<T>>(inner));
			}

			template <typename Func>
			boost::signals2::connection AddInnerSourceChangedHandler(Func &&handler)
			{
				return mInnerSourceChanged.connect(handler);
			}
	};
}

#endif
