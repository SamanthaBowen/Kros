#ifndef Unicorn_Core_Expressive_Common_Standard_Collections_Operable_hpp
#define Unicorn_Core_Expressive_Common_Standard_Collections_Operable_hpp

#include <memory>

#include "../../Symbolic/Common/detail/DeclarationMacros.hpp"
#include "../../Symbolic/Common/Standard.Collections.hpp"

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
		namespace Collections
		{
			DECLARE_GLOBAL_NAMESPACE(Collections, Operable)
			{
				DECLARE_GLOBAL_NAMESPACE(Operable, OperableCollection)
				{
					Expressions::Apply Apply(Expressions::Expression &&elementType)
					{
						return Expressions::Apply(expression(), elementType);
					}
				}

				DECLARE_GLOBAL_NAMESPACE(Operable, OperableList)
				{
					Expressions::Apply Apply(Expressions::Expression &&elementType)
					{
						return Expressions::Apply(expression(), elementType);
					}

					DECLARE_FIELD(Insert);
					DECLARE_FIELD(RemoveAt);
				}

				DECLARE_GLOBAL_NAMESPACE(Operable, OperableSet)
				{
					Expressions::Apply Apply(Expressions::Expression &&elementType)
					{
						return Expressions::Apply(expression(), elementType);
					}

					DECLARE_FIELD(Add);
					DECLARE_FIELD(Remove);
				}

				DECLARE_GLOBAL_NAMESPACE(Operable, OperableMap)
				{
					Expressions::Apply Apply(Expressions::Expression &&keyType, Expressions::Expression &&valueType)
					{
						return Expressions::Apply(Expressions::Apply(expression(), keyType), valueType);
					}

					DECLARE_FIELD(RemoveAt);
				}

				DECLARE_GLOBAL_NAMESPACE(Operable, Queue)
				{
					Expressions::Apply Apply(Expressions::Expression &&elementType)
					{
						return Expressions::Apply(expression(), elementType);
					}

					DECLARE_FIELD(Front);
					DECLARE_FIELD(Enqueue);
					DECLARE_FIELD(Dequeue);
				}

				DECLARE_GLOBAL_NAMESPACE(Operable, Stack)
				{
					Expressions::Apply Apply(Expressions::Expression &&elementType)
					{
						return Expressions::Apply(expression(), elementType);
					}

					DECLARE_FIELD(Top);
					DECLARE_FIELD(Push);
					DECLARE_FIELD(Pop);
				}

				DECLARE_GLOBAL_NAMESPACE(Operable, Deque)
				{
					Expressions::Apply Apply(Expressions::Expression &&elementType)
					{
						return Expressions::Apply(expression(), elementType);
					}

					DECLARE_FIELD(Front);
					DECLARE_FIELD(Back);
					DECLARE_FIELD(PushFront);
					DECLARE_FIELD(PushBack);
					DECLARE_FIELD(PopFront);
					DECLARE_FIELD(PopBack);
				}
			}
		}
	}
}
}
}
}

#endif
