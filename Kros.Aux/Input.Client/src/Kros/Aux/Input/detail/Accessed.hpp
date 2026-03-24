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

#ifndef Kros_Aux_Input_detail_Accessed_hpp
#define Kros_Aux_Input_detail_Accessed_hpp

#include <any>

#include "../Path.hpp"

namespace Kros::Aux::Input::detail
{
	class AccessedImplBase
	{
		public:
			AccessedImplBase(std::any &&value);
			virtual ~AccessedImplBase() = default;

			const std::any &Access() const;
			virtual const std::any *TryAccess(const Path<void> &path) const = 0;
		protected:
			const std::any mValue;
	};

	inline AccessedImplBase::AccessedImplBase(std::any &&value) :
		mValue(std::move(value))
	{
	}

	inline const std::any &AccessedImplBase::Access() const
	{
		return mValue;
	}

	template <typename T>
	class AccessedImpl :
		public AccessedImplBase
	{
		public:
			AccessedImpl(T &&value);
			virtual ~AccessedImpl() = default;

			virtual const std::any *TryAccess(const Path<void> &path) const override final;
	};

	template <typename T>
	inline AccessedImpl<T>::AccessedImpl(T &&value) :
		AccessedImplBase(std::move(value))
	{
	}

	template <typename T>
	inline const std::any *AccessedImpl<T>::TryAccess(const Path<void> &path) const
	{
		return &mValue;
	}

	class Accessed
	{
		public:
			template <typename T>
			Accessed(T &&value);

			const std::any &Access() const;
			const std::any *TryAccess(const Path<void> &path) const;

			template <typename T>
			const T *TryAccess(const Path<void> &path) const;
		private:
			std::unique_ptr<AccessedImplBase> mImpl;
	};

	template <typename T>
	inline Accessed::Accessed(T &&value) :
		mImpl(std::make_unique<AccessedImpl<T>>(std::move(value)))
	{
	}

	inline const std::any &Accessed::Access() const
	{
		return mImpl->Access();
	}

	inline const std::any *Accessed::TryAccess(const Path<void> &path) const
	{
		if (path.empty())
			return &Access();
		else
			return mImpl->TryAccess(path);
	}

	template <typename T>
	inline const T *Accessed::TryAccess(const Path<void> &path) const
	{
		return std::any_cast<const T *>(TryAccess(path));
	}
}

#endif
