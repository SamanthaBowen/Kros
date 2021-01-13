using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public static class TemplateParameterTypeUtilities
	{
		public static VariadicTemplateParameterType MakeTemplateVariadic(this ITemplateParameterType elementType)
		{
			return new VariadicTemplateParameterType(elementType);
		}
	}
}
