using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public static class FunctionUtilities
	{
		public static void AddParameters(this IFunctionDeclaration function, IEnumerable<KeyValuePair<Identifier, IType>> parameters)
		{
			foreach (var param in parameters)
				function.AddParameter(param.Key, param.Value);
		}
	}
}
