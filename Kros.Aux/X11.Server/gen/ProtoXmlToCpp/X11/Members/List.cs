using System;
using System.Collections.Generic;
using System.Linq;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class List :
		Member
	{
		public static readonly XName XmlName = XName.Get("list");
		protected static readonly XName sNameXmlName = XName.Get("name");
		protected static readonly XName sElementTypeXmlName = XName.Get("type");

		public string Name { get; private set; }
		public IType ElementType { get; private set; }
		public Expression Count { get; private set; }

		public List(Protocol protocol, XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sNameXmlName)
					Name = attribute.Value;
				else if (attributeName == sElementTypeXmlName)
					ElementType = protocol.TypesByName[attribute.Value];
				else
					unknownAttributeNames.Add(attributeName);
			}

			var elements = xml.Elements().ToArray();

			if (elements.Length == 0)
				Count = null;
			else if (elements.Length == 1)
				Count = Expression.FromXml(elements[0]);
			else
				throw new NotSupportedException("Lists must have one Count expression.");
			
			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown List Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown List Element Name: " + unknownElementName.ToString());
		}
	}
}
