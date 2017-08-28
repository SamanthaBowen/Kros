#ifndef Unicorn_Core_Expressive_Common_Standard_Collections_hpp
#define Unicorn_Core_Expressive_Common_Standard_Collections_hpp

#include <memory>

#include "Standard.hpp"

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
		DECLARE_STANDARD_GLOBAL_NAMESPACE(Collections)
		{
			DECLARE_GLOBAL_BINARY_OPERATOR(Collections, Contains);
			DECLARE_GLOBAL_BINARY_OPERATOR(Collections, ItemAccess);
			DECLARE_GLOBAL_BINARY_OPERATOR(Collections, AppendRight);
			DECLARE_GLOBAL_BINARY_OPERATOR(Collections, AppendLeft);
			DECLARE_GLOBAL_BINARY_OPERATOR(Collections, Concat);

			DECLARE_GLOBAL_NAMESPACE(Collections, Collection)
			{
				inline Expressions::Apply Apply(Expressions::Expression &&elementType)
				{
					return Expressions::Apply(expression(), elementType);
				}

				DECLARE_FIELD(Count);
				DECLARE_FIELD(CountOf);
			}

			DECLARE_GLOBAL_NAMESPACE(Collections, List)
			{
				DECLARE_SYMBOL(Element);

				inline Expressions::Apply Apply(Expressions::Expression &&elementType)
				{
					return Expressions::Apply(expression(), elementType);
				}
			}

			DECLARE_GLOBAL_NAMESPACE(Collections, Array)
			{
				DECLARE_SYMBOL(Element);
				DECLARE_SYMBOL(Length);

				inline Expressions::Apply Apply(Expressions::Expression &&elementType, Expressions::Expression &&length)
				{
					return Expressions::Apply(Expressions::Apply(expression(), elementType), length);
				}
			}

			DECLARE_GLOBAL_NAMESPACE(Collections, Set)
			{
				inline Expressions::Apply Apply(Expressions::Expression &&elementType)
				{
					return Expressions::Apply(expression(), elementType);
				}
			}

			DECLARE_GLOBAL_NAMESPACE(Collections, Multiset)
			{
				inline Expressions::Apply Apply(Expressions::Expression &&elementType)
				{
					return Expressions::Apply(expression(), elementType);
				}
			}

			DECLARE_GLOBAL_NAMESPACE(Collections, Map)
			{
				DECLARE_SYMBOL(Key);
				DECLARE_SYMBOL(Value);

				inline Expressions::Apply Apply(Expressions::Expression &&keyType, Expressions::Expression &&valueType)
				{
					return Expressions::Apply(Expressions::Apply(expression(), keyType), valueType);
				}

				DECLARE_FIELD(Entries);
				DECLARE_FIELD(Keys);
				DECLARE_FIELD(Values);
			}

			DECLARE_GLOBAL_NAMESPACE(Collections, Orderedset)
			{
				inline Expressions::Apply Apply(Expressions::Expression &&elementType)
				{
					return Expressions::Apply(expression(), elementType);
				}
			}
		}
	}
}
}
}
}

#endif
