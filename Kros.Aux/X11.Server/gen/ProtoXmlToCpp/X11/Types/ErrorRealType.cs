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
	// TODO: Rename to ErrorOriginalType.
	public class ErrorRealType :
		ErrorType
	{
		public static readonly XName XmlName = XName.Get("error");

		private Structure mStructure;

		public ErrorRealType(Protocol protocol, XElement xml) :
			base(xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			mStructure = new Structure(protocol, xml);

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (!ErrorType.SupportsAttribute(attributeName))
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (!ErrorType.SupportsElement(elementName) && !Member.GetIsXmlName(elementName))
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("\tUnknown Error Type Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("\tUnknown Error Type Element Name: " + unknownElementName.ToString());
		}
	}
}
