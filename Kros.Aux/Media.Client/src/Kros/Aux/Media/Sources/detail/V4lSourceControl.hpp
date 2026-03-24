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

#ifndef Kros_Aux_Media_Sources_detail_V4lSourceControl_hpp
#define Kros_Aux_Media_Sources_detail_V4lSourceControl_hpp

#include "../V4lSource.hpp"

namespace Kros::Aux::Media::Sources
{
	template <typename T>
	inline V4lSource::Control<T, std::enable_if_t<std::is_arithmetic_v<T>>>::Control(V4lSource *source, IntegerControlImpl *impl) :
		Control(source, impl, Utils::identity())
	{
	}

	template <typename T>
	template <typename Op>
	inline V4lSource::Control<T, std::enable_if_t<std::is_arithmetic_v<T>>>::Control(V4lSource *source, IntegerControlImpl *impl, Op &&conversion) :
		ControlBase(source, impl->Id),
		mImpl(impl),
		mConversion(std::forward<Op>(conversion))
	{
	}

	template <typename T>
	inline T V4lSource::Control<T, std::enable_if_t<std::is_arithmetic_v<T>>>::GetMinimum() const
	{
		return mConversion(mImpl->Minimum);
	}

	template <typename T>
	inline T V4lSource::Control<T, std::enable_if_t<std::is_arithmetic_v<T>>>::GetMaximum() const
	{
		return mConversion(mImpl->Maximum);
	}

	template <typename T>
	inline T V4lSource::Control<T, std::enable_if_t<std::is_arithmetic_v<T>>>::GetStep() const
	{
		return mConversion(mImpl->Step);
	}

	template <typename T>
	inline T V4lSource::Control<T, std::enable_if_t<std::is_arithmetic_v<T>>>::GetDefaultValue() const
	{
		return mConversion(mImpl->DefaultValue);
	}

	template <typename T>
	inline T V4lSource::Control<T, std::enable_if_t<std::is_arithmetic_v<T>>>::GetValue() const
	{
		return mConversion(mImpl->GetValue(mSource.get()));
	}

	template <typename T>
	inline void V4lSource::Control<T, std::enable_if_t<std::is_arithmetic_v<T>>>::SetValue(T value)
	{
		return mImpl->SetValue(mSource.get(), inverse(mConversion)(value));
	}

	template <typename X, typename Y>
	template <typename Op>
	inline V4lSource::Control<boost::units::quantity<X, Y>>::Control(V4lSource *source, IntegerControlImpl *impl, Op &&conversion) :
		ControlBase(source, impl->Id),
		mImpl(impl),
		mConversion(std::forward<Op>(conversion))
	{
	}

	template <typename X, typename Y>
	inline boost::units::quantity<X, Y> V4lSource::Control<boost::units::quantity<X, Y>>::GetMinimum() const
	{
		return mConversion(mImpl->Minimum);
	}

	template <typename X, typename Y>
	inline boost::units::quantity<X, Y> V4lSource::Control<boost::units::quantity<X, Y>>::GetMaximum() const
	{
		return mConversion(mImpl->Maximum);
	}

	template <typename X, typename Y>
	inline boost::units::quantity<X, Y> V4lSource::Control<boost::units::quantity<X, Y>>::GetStep() const
	{
		return mConversion(mImpl->Step);
	}

	template <typename X, typename Y>
	inline boost::units::quantity<X, Y> V4lSource::Control<boost::units::quantity<X, Y>>::GetDefaultValue() const
	{
		return mConversion(mImpl->DefaultValue);
	}

	template <typename X, typename Y>
	inline boost::units::quantity<X, Y> V4lSource::Control<boost::units::quantity<X, Y>>::GetValue() const
	{
		return mConversion(mImpl->GetValue(mSource.get()));
	}

	template <typename X, typename Y>
	inline void V4lSource::Control<boost::units::quantity<X, Y>>::SetValue(boost::units::quantity<X, Y> value)
	{
		return mImpl->SetValue(mSource.get(), inverse(mConversion)(value));
	}

	inline V4lSource::Control<bool>::Control(V4lSource *source, BooleanControlImpl *impl) :
		ControlBase(source, impl->Id),
		mImpl(impl),
		mGetDefaultValue([](const Control *control) { return static_cast<BooleanControlImpl*>(control->mImpl)->DefaultValue; }),
		mGetValue([](const Control *control) { return static_cast<BooleanControlImpl*>(control->mImpl)->GetValue(control->mSource.get()); }),
		mSetValue([](const Control *control, bool value) { return static_cast<BooleanControlImpl*>(control->mImpl)->SetValue(control->mSource.get(), value); })
	{
	}

	template <typename Op>
	inline V4lSource::Control<bool>::Control(V4lSource *source, EnumMenuControlImpl *impl, Op &&conversion) :
		ControlBase(source, impl->Id),
		mImpl(impl),
		mGetDefaultValue
		(
			[conversion](const Control *control)
			{
				return conversion(static_cast<EnumMenuControlImpl*>(control->mImpl)->DefaultValue);
			}
		),
		mGetValue
		(
			[conversion](const Control *control)
			{
				return conversion(static_cast<EnumMenuControlImpl*>(control->mImpl)->GetValue(control->mSource.get()));
			}
		),
		mSetValue
		(
			[conversionInverse=inverse(conversion)](const Control *control, bool value)
			{
				return static_cast<EnumMenuControlImpl*>(control->mImpl)->SetValue(control->mSource.get(), conversionInverse(value));
			}
		)
	{
	}

	inline bool V4lSource::Control<bool>::GetDefaultValue() const
	{
		return mGetDefaultValue(this);
	}

	inline bool V4lSource::Control<bool>::GetValue() const
	{
		return mGetValue(this);
	}

	inline void V4lSource::Control<bool>::SetValue(bool value)
	{
		return mSetValue(this, value);
	}

	template <size_t N>
	inline V4lSource::Control<std::bitset<N>>::Control(V4lSource *source, BitmaskControlImpl *impl) :
		ControlBase(source, impl->Id),
		mImpl(impl)
	{
	}

	// TODO: Implement for Bitset

	inline V4lSource::Control<std::string>::Control(V4lSource *source, StringControlImpl *impl) :
		ControlBase(source, impl->Id),
		mImpl(impl)
	{
	}

	// TODO: Implement for String

	template <typename T>
	inline V4lSource::Control<T, std::enable_if_t<std::is_enum_v<T>>>::Control(V4lSource *source, EnumMenuControlImpl *impl) :
		ControlBase(source, impl->Id),
		mImpl(impl)
	{
	}

	// TODO: Implement for Enum Menu
}

#endif
