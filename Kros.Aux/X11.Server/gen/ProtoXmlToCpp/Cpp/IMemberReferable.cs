using System;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IMemberReferable :
		INameable
	{
		Identifier Identifier { get; }
	}
}
