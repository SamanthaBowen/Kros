using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public static class FunctionGroupUtilities
	{
		public static FunctionGroupTemplateInstance MakeInstance(this IFunctionGroup functionGroup, params ITemplateArgument[] templateArguments)
		{
			return new FunctionGroupTemplateInstance(functionGroup, templateArguments);
		}
	}
}
