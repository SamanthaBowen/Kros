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

#ifndef Xr_Result_hpp
#define Xr_Result_hpp

#include <system_error>
#include <openxr/openxr.h>

namespace Xr
{
	const std::error_category &xr_category() noexcept;
	
	class Result
	{
		public:
			Result() = default;
			constexpr Result(XrResult internal);
			
			constexpr operator XrResult() const;
			
			constexpr bool GetIsSuccess() const;
			constexpr bool GetIsNonTimeoutSuccess() const;
		private:
			XrResult mInternal;
	};
	
	inline std::error_code make_error_code(Xr::Result e)
	{
		return std::error_code(e, xr_category());
	}
	
	inline std::error_condition make_error_condition(Xr::Result e)
	{
		return std::error_condition(e, xr_category());
	}
	
	inline constexpr Result::Result(XrResult internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr Result::operator XrResult() const
	{
		return mInternal;
	}
	
	inline constexpr bool Result::GetIsSuccess() const
	{
		return XR_SUCCEEDED(mInternal);
	}
	
	inline constexpr bool Result::GetIsNonTimeoutSuccess() const
	{
		return
			GetIsSuccess() and
			(mInternal != XR_TIMEOUT_EXPIRED);
	}
}

#endif
