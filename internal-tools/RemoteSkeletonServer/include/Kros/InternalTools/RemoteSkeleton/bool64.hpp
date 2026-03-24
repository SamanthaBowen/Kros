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

#ifndef Kros_InternalTools_RemoteSkeleton_bool64_hpp
#define Kros_InternalTools_RemoteSkeleton_bool64_hpp

namespace Kros::InternalTools::RemoteSkeleton
{
	// TODO: Move to Utils::Layout?
	class bool64
	{
		public:
			constexpr bool64(bool value) :
				mValue(value)
			{
			}

			constexpr operator bool() const
			{
				return bool(mValue);
			}
		private:
			uint64_t mValue;
	};

	static_assert(std::is_standard_layout<bool64>::value and sizeof(bool64) == sizeof(uint64_t));
}

#endif
