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

#ifndef Kros_XrUi_Sources_TieSource_hpp
#define Kros_XrUi_Sources_TieSource_hpp

#include <functional>

#include "Source.hpp"

namespace Kros::XrUi::Sources
{
	template <typename T>
	class TieSource;

	//! \brief A Source which adapts the values of two sources into a single std::pair value.
	template <typename T0, typename T1>
	class TieSource<std::pair<T0, T1>> :
		public Source<std::pair<T0, T1>>
	{
		private:
			using OptionalValue = std::optional<std::pair<T0, T1>>;

			std::shared_ptr<Source<T0>> mSource0;
			std::shared_ptr<Source<T1>> mSource1;

			boost::signals2::scoped_connection mValue0ChangedConnection;
			boost::signals2::scoped_connection mValue1ChangedConnection;
			typename Source<std::pair<T0, T1>>::ValueChangedEvent mValueChanged;
		public:
			template <typename S0, typename S1>
			TieSource(std::shared_ptr<S0> source0, std::shared_ptr<S1> source1) :
				mSource0(std::move(source0)),
				mSource1(std::move(source1))
			{
				mValue0ChangedConnection =
					mSource0->AddValueChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							const auto v1 = mSource1->TryGetValue();

							if (v1)
								mValueChanged
								(
									o ? std::pair<T0, T1>{*o, *v1} : OptionalValue(std::nullopt),
									n ? std::pair<T0, T1>{*n, *v1} : OptionalValue(std::nullopt)
								);
						}
					);

				mValue1ChangedConnection =
					mSource1->AddValueChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							const auto v0 = mSource0->TryGetValue();

							if (v0)
								mValueChanged
								(
									o ? std::pair<T0, T1>{*v0, *o} : OptionalValue(std::nullopt),
									n ? std::pair<T0, T1>{*v0, *n} : OptionalValue(std::nullopt)
								);
						}
					);
			}

			virtual ~TieSource() override = default;

			virtual bool CanGetValue() const override
			{
				return mSource0->CanGetValue() && mSource1->CanGetValue();
			}

			virtual const std::pair<T0, T1> GetValue() const override
			{
				return { mSource0->GetValue(), mSource1->GetValue() };
			}

			virtual const std::optional<std::pair<T0, T1>> TryGetValue() const override
			{
				const auto v0 = mSource0->TryGetValue();
				const auto v1 = mSource1->TryGetValue();

				if (v0 && v1)
					return std::pair<T0, T1> { *v0, *v1 };
				else
					return std::nullopt;
			}

			virtual bool CanSetValue() const override
			{
				return mSource0->CanSetValue() && mSource1->CanSetValue();
			}

			virtual void SetValue(const std::pair<T0, T1> &value) override
			{
				mSource0->SetValue(value.first);
				mSource1->SetValue(value.second);
			}

			virtual bool TrySetValue(const std::pair<T0, T1> &value) override
			{
				bool success0 = mSource0->TrySetValue(value.first);
				bool success1 = mSource1->TrySetValue(value.second);

				if (success0 && success1)
					return true;
				else if (!success0 && !success1)
					return false;
				else
					throw std::logic_error("Tie Source TrySetValue partial failure.");
			}

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<std::pair<T0, T1>>::ValueChangedHandler &handler) override
			{
				return mValueChanged.connect(handler);
			}
	};
}

#endif
