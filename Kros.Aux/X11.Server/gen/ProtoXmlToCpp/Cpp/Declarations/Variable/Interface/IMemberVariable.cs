using System;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IMemberVariable :
		IVariable, IMemberReferable
	{
		bool IsStatic { get; }
	}
}
