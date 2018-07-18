using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IMemberVariable :
		IVariable, IMemberReferable
	{
		bool IsStatic { get; }
	}
}
