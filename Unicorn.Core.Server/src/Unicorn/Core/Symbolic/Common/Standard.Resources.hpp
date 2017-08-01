#ifndef Unicorn_Core_Expressive_Common_Standard_Resources_hpp
#define Unicorn_Core_Expressive_Common_Standard_Resources_hpp

#include <memory>

#include "../../Symbolic/Common/detail/DeclarationMacros.hpp"
#include "../../Symbolic/Common/Standard.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Common
{
	namespace Standard
	{
		DECLARE_STANDARD_GLOBAL_NAMESPACE(Resources)
		{
			DECLARE_GLOBAL_NAMESPACE(Resources, Uuid)
			{
				DECLARE_FIELD(Value);
			}

			DECLARE_GLOBAL_NAMESPACE(Resources, Uri)
			{
				DECLARE_FIELD(Scheme);
			}

			DECLARE_GLOBAL_NAMESPACE(Resources, Url)
			{
				DECLARE_GLOBAL_NAMESPACE(Url, Authority)
				{
					DECLARE_GLOBAL_NAMESPACE(Url, Authentication)
					{
						DECLARE_FIELD(Username);
						DECLARE_FIELD(Passphrase);
					}

					DECLARE_FIELD(Host);
					DECLARE_FIELD(Port);
				}

				DECLARE_FIELD(Path);
				DECLARE_FIELD(Query);
				DECLARE_FIELD(Fragment);
			}

			DECLARE_GLOBAL_NAMESPACE(Resources, Urn)
			{
				DECLARE_FIELD(Namespace);
				DECLARE_FIELD(NamespaceSpecificData);
			}

			DECLARE_GLOBAL_NAMESPACE(Resources, Ip)
			{
				DECLARE_GLOBAL_MEMBER(Ip, Address);
			}

			DECLARE_GLOBAL_NAMESPACE(Resources, Ip6)
			{
				DECLARE_GLOBAL_NAMESPACE(Ip6, Address)
				{
					DECLARE_FIELD(Value);
				}
			}

			DECLARE_GLOBAL_NAMESPACE(Resources, Ip4)
			{
				DECLARE_GLOBAL_NAMESPACE(Ip4, Address)
				{
					DECLARE_FIELD(Value);
				}
			}
		}
	}
}
}
}
}

#endif
