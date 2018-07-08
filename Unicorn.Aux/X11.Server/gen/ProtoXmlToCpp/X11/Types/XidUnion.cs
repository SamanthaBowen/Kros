using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class XidUnion :
		XidType
	{
		public static readonly XName XmlName = XName.Get("xidunion");
		private static readonly XName sMemberXmlName = XName.Get("type");

		private List<XidType> mMembers = new List<XidType>();

		public XidUnion(Protocol protocol, XElement xml) :
			base(xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (!Type.SupportsAttribute(attributeName))
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (elementName == sMemberXmlName)
					mMembers.Add(protocol.XidOriginalTypesByName[element.Value]);
				else if (!Type.SupportsElement(elementName))
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("\tUnknown Xid Union Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("\tUnknown Xid Union Element Name: " + unknownElementName.ToString());
		}
	}
}
