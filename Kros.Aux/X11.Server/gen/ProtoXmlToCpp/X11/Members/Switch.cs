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
	public class Switch :
		Member
	{
		public static readonly XName XmlName = XName.Get("switch");
		protected static readonly XName sNameXmlName = XName.Get("name");

		private List<SwitchBitCase> mCases = new List<SwitchBitCase>();

		public string Name { get; private set; }
		public Expression Condition { get; private set; }

		public IEnumerable<SwitchBitCase> Cases
		{
			get
			{
				return mCases;
			}
		}

		public Switch(Protocol protocol, XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sNameXmlName)
					Name = attribute.Value;
				else
					unknownAttributeNames.Add(attributeName);
			}

			var conditionElement = xml.Elements().First();

			Condition = Expression.FromXml(conditionElement);

			foreach (var element in conditionElement.ElementsAfterSelf())
			{
				var elementName = element.Name;

				if (elementName == SwitchBitCase.XmlName)
					mCases.Add(new SwitchBitCase(protocol, element));
				else
					unknownElementNames.Add(elementName);
			}
			
			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown Switch Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown Switch Element Name: " + unknownElementName.ToString());
		}
	}
}
