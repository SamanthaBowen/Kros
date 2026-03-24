/*
	ProtoXmlToCpp
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class EventOriginalType :
		EventType, IStructoid
	{
		public static readonly XName XmlName = XName.Get("event");
		private static readonly XName sNoSequenceNumberXmlName = XName.Get("no-sequence-number");
		private static readonly XName sIsXgeXmlName = XName.Get("xge");

		public bool NoSequenceNumber { get; private set; }
		public bool IsXge { get; private set; }

		private Structure mStructure;

		public IEnumerable<Member> Members => mStructure.Members;

		public EventOriginalType(Protocol protocol, XElement xml) :
			base(xml)
		{
			mStructure = new Structure(protocol, xml);

			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sNoSequenceNumberXmlName)
					NoSequenceNumber = bool.Parse(attribute.Value);
				else if (attributeName == sIsXgeXmlName)
					IsXge = bool.Parse(attribute.Value);
				else if (!EventType.SupportsAttribute(attributeName))
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (!EventType.SupportsElement(elementName) && !Member.GetIsXmlName(elementName))
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("\tUnknown Event Type Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("\tUnknown Event Type Element Name: " + unknownElementName.ToString());
		}
	}
}
