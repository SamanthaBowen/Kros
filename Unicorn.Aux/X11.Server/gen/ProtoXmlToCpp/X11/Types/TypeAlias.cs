using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class TypeAlias :
		Type
	{
		public static readonly XName XmlName = XName.Get("typedef");
		protected static readonly new XName sNameXmlName = XName.Get("newname");
		protected static readonly XName sAliasXmlName = XName.Get("oldname");

		public Type Alias { get; private set; }

		public TypeAlias(Protocol protocol, XElement xml) :
			base(xml.Attribute(sNameXmlName).Value, xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sAliasXmlName)
					Alias = protocol.TypesByName[attribute.Value];
				else if ((attributeName != sNameXmlName) && !Type.SupportsAttribute(attributeName))
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (!Type.SupportsElement(elementName))
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("\tUnknown Type Alias Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("\tUnknown Type Alias Element Name: " + unknownElementName.ToString());
		}
	}
}
