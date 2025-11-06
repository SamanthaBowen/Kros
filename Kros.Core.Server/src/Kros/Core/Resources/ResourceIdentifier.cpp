#include "ResourceIdentifier.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;

ResourceIdentifier::ResourceIdentifier(uri uri) :
	mUri(uri)
{
}

ResourceIdentifier::operator Utils::uri() const
{
	return mUri;
}

utf8 ResourceIdentifier::GetScheme() const
{
	return mUri.scheme();
}

optional<uriauthority_view> ResourceIdentifier::GetAuthority() const
{
	return mUri.authority();
}

uripath_view ResourceIdentifier::GetPath() const
{
	return mUri.path();
}
