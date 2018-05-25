using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Protocols
{
	public class Field :
		Member
	{
		public static readonly XName XmlName = XName.Get("field");
		protected static readonly XName sNameXmlName = XName.Get("name");
		protected static readonly XName sTypeXmlName = XName.Get("type");
		protected static readonly XName sEnumXmlName = XName.Get("enum");
		protected static readonly XName sMaskXmlName = XName.Get("mask");
		protected static readonly XName sAltEnumXmlName = XName.Get("altenum");

		public string Name { get; private set; }

		private string mType;
		private string mEnum;
		private string mMask;
		private string mAltEnum;

		public Field(XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sNameXmlName)
					Name = attribute.Value;
				else if (attributeName == sTypeXmlName)
					mType = attribute.Value;
				else if (attributeName == sEnumXmlName)
					mEnum = attribute.Value;
				else if (attributeName == sMaskXmlName)
					mMask = attribute.Value;
				else if (attributeName == sAltEnumXmlName)
					mAltEnum = attribute.Value;
				else
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown Field Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown Field Element Name: " + unknownElementName.ToString());
		}
	}
}
