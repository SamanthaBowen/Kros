using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class Primitive :
		Type, IProtocolType
	{
		public byte ProtocolSize { get; private set; }

		public Primitive(string name, byte protocolSize) :
			base(name)
		{
			ProtocolSize = protocolSize;
		}
	}
}
