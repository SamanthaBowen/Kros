using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ClassTemplate :
		SimpleMember, INamespaceScoped, ITemplate<Class>
	{
		public ClassType ClassType { get; set; }

		internal ClassTemplate(Namespace parent, Identifier identifier, ClassType classType) :
			base(parent, identifier)
		{
			ClassType = classType;
		}

		public IType MakeInstance(IEnumerable<ITemplateArgument> arguments)
		{
			return new TemplateInstanceType(this, arguments);
		}

		public IType MakeInstance(params ITemplateArgument[] arguments)
		{
			return MakeInstance((IEnumerable<ITemplateArgument>)arguments);
		}
	}
}
