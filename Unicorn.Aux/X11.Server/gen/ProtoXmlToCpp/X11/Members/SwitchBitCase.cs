using System;
using System.Collections.Generic;
using System.Linq;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class SwitchBitCase :
		Member
	{
		public static readonly XName XmlName = XName.Get("bitcase");

		public EnumRef ConditionValue { get; private set; }
		public Member Member { get; private set; }

		public SwitchBitCase(Protocol protocol, XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				unknownAttributeNames.Add(attributeName);
			}

			var elements = xml.Elements().ToArray();

			if (elements.Length != 2)
				throw new NotSupportedException("Switch bit case must have an enum ref and a Member.");

			if (elements[0].Name == EnumRef.XmlName)
				ConditionValue = new EnumRef(protocol, elements[0]);
			else
				Console.WriteLine("Unknown Switch Element Name: " + elements[0].Name.ToString());
			
			Member = Member.FromXml(protocol, elements[1]);
			
			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown Switch Attribute Name: " + unknownAttributeName.ToString());
		}
	}
}
