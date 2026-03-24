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
using System.Linq;
using System.Xml.Linq;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.X11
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
