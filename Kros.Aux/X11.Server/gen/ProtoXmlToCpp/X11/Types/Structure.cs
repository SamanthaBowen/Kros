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
	public class Structure
	{
		private List<Member> mMembers = new List<Member>();

		public IEnumerable<Member> Members
		{
			get
			{
				return mMembers;
			}
		}

		public Structure(Protocol protocol, XElement xml)
		{
			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (Member.GetIsXmlName(elementName))
					mMembers.Add(Member.FromXml(protocol, element));
			}
		}
	}
}
