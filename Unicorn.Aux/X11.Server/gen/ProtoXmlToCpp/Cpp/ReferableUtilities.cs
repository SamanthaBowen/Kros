using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public static class ReferableUtilities
	{
		public static Reference Refer(this IReferable target)
		{
			return new Reference(target);
		}
	}
}
