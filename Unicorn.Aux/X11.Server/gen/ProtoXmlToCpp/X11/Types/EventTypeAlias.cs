using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class EventTypeAlias :
		EventType
	{
		public static readonly XName XmlName = XName.Get("eventcopy");
		private static readonly XName sAliasXmlName = XName.Get("ref");

		public EventOriginalType Alias { get; private set; }

		public EventTypeAlias(Protocol protocol, XElement xml) :
			base(xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sAliasXmlName)
					Alias = protocol.EventOriginalTypesByName[attribute.Value];
				else if (!EventType.SupportsAttribute(attributeName))
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (!EventType.SupportsElement(elementName))
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("\tUnknown Event Type Alias Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("\tUnknown Event Type Alias Element Name: " + unknownElementName.ToString());
		}
	}
}
