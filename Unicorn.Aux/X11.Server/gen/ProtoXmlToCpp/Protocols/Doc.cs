using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Protocols
{
	public class Doc
	{
		public static readonly XName XmlName = XName.Get("doc");

		public Doc(XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				unknownElementNames.Add(elementName);
			}

			/*
			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown Doc Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown Doc Element Name: " + unknownElementName.ToString());
			*/
		}
	}
}
