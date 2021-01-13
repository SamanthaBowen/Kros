using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public abstract class XidType :
		Type
	{
		protected XidType(XElement xml) :
			base(xml)
		{
		}
	}
}
