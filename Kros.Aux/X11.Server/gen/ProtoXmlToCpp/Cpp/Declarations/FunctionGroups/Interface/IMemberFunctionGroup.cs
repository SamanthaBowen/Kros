using System;
using System.Collections.Generic;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IMemberFunctionGroup :
		IFunctionGroup<IMemberFunctionOverload>, IMemberReferable
	{
	}
}
