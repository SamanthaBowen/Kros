using System;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Protocols
{
	public abstract class Member
	{
		public static bool GetIsXmlName(XName xmlName)
		{
			if (xmlName == ExpressedField.XmlName)
				return true;
			else if (xmlName == Field.XmlName)
				return true;
			else if (xmlName == List.XmlName)
				return true;
			else if (xmlName == Pad.XmlName)
				return true;
			else if (xmlName == Switch.XmlName)
				return true;

			return false;
		}

		public static Member FromXml(XElement xml)
		{
			var xmlName = xml.Name;

			if (xmlName == ExpressedField.XmlName)
				return new ExpressedField(xml);
			else if (xmlName == Field.XmlName)
				return new Field(xml);
			else if (xmlName == List.XmlName)
				return new List(xml);
			else if (xmlName == Pad.XmlName)
				return new Pad(xml);
			else if (xmlName == Switch.XmlName)
				return new Switch(xml);
			else
				throw new NotSupportedException("Not a supported Member.");
		}
	}
}
