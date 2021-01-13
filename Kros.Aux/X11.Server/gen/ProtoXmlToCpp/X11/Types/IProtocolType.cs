using System;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public interface IProtocolType :
		IType
	{
		byte ProtocolSize { get; }
	}
}
