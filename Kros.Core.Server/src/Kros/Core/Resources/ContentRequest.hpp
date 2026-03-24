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

#ifndef Kros_Core_Resources_ContentRequest_hpp
#define Kros_Core_Resources_ContentRequest_hpp

#include "ResourceIdentifier.hpp"

namespace Kros::Core
{
	struct ContentRequest
	{
		// TODO: Replace this with ResourceAccess?
		ResourceIdentifier Identifier;
		// TODO: Representation?
		
		ContentRequest(ResourceIdentifier identifier);
	};
	
	inline ContentRequest::ContentRequest(ResourceIdentifier identifier) :
		Identifier(std::move(identifier))
	{
	}
};

#endif
