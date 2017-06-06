#include "../../Symbolic/Common/Standard.Resources.hpp"

#include "../../Symbolic/Common/detail/DefinitionMacros.hpp"

using namespace std;

using namespace Unicorn::Core::Symbolic::Common;

DEFINE_MEMBER(Standard, Resources, "Resources");

DEFINE_MEMBER(Standard::Resources, Uuid, "uuid");
	DEFINE_MEMBER(Standard::Resources::Uuid, Value, "Value");

DEFINE_MEMBER(Standard::Resources, Uri, "uri");
	DEFINE_MEMBER(Standard::Resources::Uri, Scheme, "Scheme");

DEFINE_MEMBER(Standard::Resources, Url, "url");
	DEFINE_MEMBER(Standard::Resources::Url, Authority, "Authority");
		DEFINE_MEMBER(Standard::Resources::Url::Authority, Authentication, "Authentication");
			DEFINE_MEMBER(Standard::Resources::Url::Authority::Authentication, Username, "Username");
			DEFINE_MEMBER(Standard::Resources::Url::Authority::Authentication, Passphrase, "Passphrase");
		DEFINE_MEMBER(Standard::Resources::Url::Authority, Host, "Host");
		DEFINE_MEMBER(Standard::Resources::Url::Authority, Port, "Port");
	DEFINE_MEMBER(Standard::Resources::Url, Path, "Path");
	DEFINE_MEMBER(Standard::Resources::Url, Query, "Query");
	DEFINE_MEMBER(Standard::Resources::Url, Fragment, "Fragment");

DEFINE_MEMBER(Standard::Resources, Urn, "urn");
	DEFINE_MEMBER(Standard::Resources::Urn, Namespace, "Namespace");
	DEFINE_MEMBER(Standard::Resources::Urn, NamespaceSpecificData, "NamespaceSpecificData");

DEFINE_MEMBER(Standard::Resources, Ip, "ip");
	DEFINE_MEMBER(Standard::Resources::Ip, Address, "address");

DEFINE_MEMBER(Standard::Resources, Ip6, "ip6");
	DEFINE_MEMBER(Standard::Resources::Ip6, Address, "address");
		DEFINE_MEMBER(Standard::Resources::Ip6::Address, Value, "Value");

DEFINE_MEMBER(Standard::Resources, Ip4, "ip4");
	DEFINE_MEMBER(Standard::Resources::Ip4, Address, "address");
		DEFINE_MEMBER(Standard::Resources::Ip4::Address, Value, "Value");
