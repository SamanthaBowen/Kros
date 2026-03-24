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

#ifndef Kros_Aux_X11_Extension_hpp
#define Kros_Aux_X11_Extension_hpp

#include "latin1.hpp"
#include "Protocol/MajorOpcode.hpp"
#include "Protocol/ResponseType.hpp"
#include "ErrorCode.hpp"

namespace Kros::Aux::X11
{
	namespace detail
	{
		class ExtensionManager;
	}

	class Extension
	{
		friend detail::ExtensionManager;

		public:
			const latin1 &GetName() const;
			bool GetIsRegistered() const;
			Protocol::MajorOpcode GetMajorOpcode() const;

			bool GetOwns(Protocol::MajorOpcode majorOpcode) const;

			void Register
			(
				Protocol::MajorOpcode majorOpcode,
				Protocol::ResponseType eventCodesBase,
				ErrorCode errorCodesBase
			);
		private:
			latin1 mName;
			bool mIsRegistered;
			Protocol::MajorOpcode mMajorOpcode;
			Protocol::ResponseType mEventCodesBase;
			ErrorCode mErrorCodesBase;

			Extension(latin1 name);

			Extension
			(
				latin1 name,
				Protocol::MajorOpcode majorOpcode,
				Protocol::ResponseType eventCodesBase,
				ErrorCode errorCodesBase
			);
	};

	inline const latin1 &Extension::GetName() const
	{
		return mName;
	}

	inline bool Extension::GetIsRegistered() const
	{
		return mIsRegistered;
	}
}

#endif
