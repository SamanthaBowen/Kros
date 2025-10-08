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
