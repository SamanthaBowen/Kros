using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalTemplateInstanceFunction :
		TemplateInstanceFunction<GlobalFunctionTemplate>
	{
		internal GlobalTemplateInstanceFunction(GlobalFunctionTemplate template, IEnumerable<ITemplateArgument> templateArguments) :
			base(template, templateArguments)
		{
		}
	}
}
