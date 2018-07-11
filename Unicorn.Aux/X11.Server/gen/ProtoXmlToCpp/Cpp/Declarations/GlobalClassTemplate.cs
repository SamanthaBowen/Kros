using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalClassTemplate :
		ClassDeclaration<Namespace>, IGlobalDeclaration, ITemplate<IClass>
	{
		public GlobalClassTemplate(Identifier identifier, ClassType classType = ClassType.Class) :
			this(null, identifier, classType)
		{
		}

		internal GlobalClassTemplate(Namespace parent, Identifier identifier, ClassType classType = ClassType.Class) :
			base(parent, identifier, classType)
		{
		}

		public IClass MakeInstance(IEnumerable<ITemplateArgument> arguments)
		{
			return new TemplateInstanceClass(this, arguments);
		}
	}
}
