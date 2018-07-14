using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberTemplateInstanceFunction :
		TemplateInstanceFunction<DeclaredMemberFunctionTemplate>
	{
		internal MemberTemplateInstanceFunction(DeclaredMemberFunctionTemplate template, IEnumerable<ITemplateArgument> templateArguments) :
			base(template, templateArguments)
		{
		}
	}
}
