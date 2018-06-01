using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public interface IProtocolType :
		IType
	{
		byte ProtocolSize { get; }
	}
}
