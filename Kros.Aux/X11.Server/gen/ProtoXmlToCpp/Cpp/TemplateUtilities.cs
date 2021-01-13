using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public static class TemplateUtilities
	{
		public static T MakeInstance<T>(this ITemplate<T> template, params ITemplateArgument[] arguments)
		{
			return template.MakeInstance((IEnumerable<ITemplateArgument>)arguments);
		}
	}
}
