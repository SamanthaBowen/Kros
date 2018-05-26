using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Protocols
{
	public class ErrorTypeAlias :
		ErrorType
	{
		public static readonly XName XmlName = XName.Get("errorcopy");
		private static readonly XName sAliasXmlName = XName.Get("ref");

		public string Alias { get; private set; }

		public ErrorTypeAlias(XElement xml) :
			base(xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sAliasXmlName)
					Alias = attribute.Value;
				else if (!ErrorType.SupportsAttribute(attributeName))
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (!ErrorType.SupportsElement(elementName))
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("\tUnknown Error Type Alias Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("\tUnknown Error Type Alias Element Name: " + unknownElementName.ToString());
		}
	}
}
