using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Protocols
{
	public abstract class Structoid :
		Type
	{
		protected static new bool SupportsAttribute(XName attributeName)
		{
			if (Type.SupportsAttribute(attributeName))
				return true;

			return false;
		}

		protected static new bool SupportsElement(XName elementName)
		{
			if (Type.SupportsElement(elementName))
				return true;
			else if (Member.GetIsXmlName(elementName))
				return true;

			return false;
		}

		private List<Member> mMembers = new List<Member>();

		protected Structoid(XElement xml) :
			base(xml)
		{
			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (Member.GetIsXmlName(elementName))
					mMembers.Add(Member.FromXml(element));
			}
		}
	}
}
