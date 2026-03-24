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

#ifndef Kros_Core_Resources_ContentGetAccess_hpp
#define Kros_Core_Resources_ContentGetAccess_hpp

#include <istream>
#include <memory>

#include "ContentInfo.hpp"

namespace Kros::Core
{
	class ContentGetAccess
	{
		public:
			ContentGetAccess(ContentInfo info, std::shared_ptr<std::istream> stream);
			
			const ContentInfo& GetInfo() const;
			std::shared_ptr<std::istream> GetStream();
		private:
			ContentInfo mInfo;
			std::shared_ptr<std::istream> mStream;
	};
	
	inline const ContentInfo& ContentGetAccess::GetInfo() const
	{
		return mInfo;
	}
};

#endif
