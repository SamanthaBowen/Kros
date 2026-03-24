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

#ifndef Kros_Core_Resources_ResourceIdentifier_hpp
#define Kros_Core_Resources_ResourceIdentifier_hpp

#include <optional>
#include <Kros/Utils/Resources/uri.hpp>
#include <Kros/Utils/Text/utf.hpp>

namespace Kros::Core
{
	class ResourceIdentifier
	{
		public:
			ResourceIdentifier(Utils::uri uri);
			
			template <size_t N>
			ResourceIdentifier(const char (&uri)[N]);
			
			bool operator ==(const ResourceIdentifier& rhs) const;
			bool operator !=(const ResourceIdentifier& rhs) const;
			
			operator Utils::uri() const;

			// TODO: Return ResourceScheme.
			Utils::Text::utf8 GetScheme() const;
			
			// TODO: Abstract
			std::optional<Utils::uriauthority_view> GetAuthority() const;
			
			// TODO: Abstract
			Utils::uripath_view GetPath() const;
		private:
			Utils::uri mUri;
	};
	
	template <size_t N>
	inline ResourceIdentifier::ResourceIdentifier(const char (&uri)[N]) :
		ResourceIdentifier(Utils::uri(uri))
	{
	}
	
	inline bool ResourceIdentifier::operator ==(const ResourceIdentifier& rhs) const
	{
		return mUri == rhs.mUri;
	}
	
	inline bool ResourceIdentifier::operator !=(const ResourceIdentifier& rhs) const
	{
		return mUri != rhs.mUri;
	}
};

#endif
