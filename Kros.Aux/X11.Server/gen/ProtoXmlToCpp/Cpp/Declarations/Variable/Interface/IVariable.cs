using System;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IVariable :
		IReferable
	{
		IType Type { get; set; }
	}
}
