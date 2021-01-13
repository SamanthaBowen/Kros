using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IVariable :
		IReferable
	{
		IType Type { get; set; }
	}
}
