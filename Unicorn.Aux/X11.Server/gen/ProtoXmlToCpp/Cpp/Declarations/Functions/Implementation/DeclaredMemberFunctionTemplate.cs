using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class DeclaredMemberFunctionTemplate :
		MemberFunctionTemplateDeclaration, IDeclaredMemberFunctionTemplate
	{
		internal DeclaredMemberFunctionTemplate
		(
			IClassDeclaration parent, Identifier identifier,
			IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters,
			bool isStatic, Accessibility accessibility
		) :
			base(parent, identifier, templateParameters, isStatic, accessibility)
		{
		}

		public IFunction MakeInstance(IEnumerable<ITemplateArgument> templateArguments)
		{
			return new MemberTemplateInstanceFunction(this, templateArguments);
		}
	}
}
