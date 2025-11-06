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
