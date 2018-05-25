using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Protocols
{
	public class Pad :
		Member
	{
		public static readonly XName XmlName = XName.Get("pad");
		protected static readonly XName sSizeXmlName = XName.Get("bytes");
		protected static readonly XName sAlignXmlName = XName.Get("align");

		public byte? Size { get; private set; }
		public byte? Align { get; private set; }

		public Pad(XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sSizeXmlName)
					Size = byte.Parse(attribute.Value);
				else if (attributeName == sAlignXmlName)
					Align = byte.Parse(attribute.Value);
				else
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown Pad Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown Pad Element Name: " + unknownElementName.ToString());
		}
	}
}
