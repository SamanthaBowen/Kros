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
	public abstract class Structoid :
		Type, IStructoid
	{
		protected static new bool SupportsAttribute(XName attributeName)
		{
			if (Type.SupportsAttribute(attributeName))
				return true;

			return false;
		}

		protected static new bool SupportsElement(XName elementName)
		{
			if (Type.SupportsElement(elementName))
				return true;
			else if (Member.GetIsXmlName(elementName))
				return true;

			return false;
		}

		private Structure mStructure;

		public IEnumerable<Member> Members
		{
			get
			{
				return mStructure.Members;
			}
		}

		protected Structoid(Protocol protocol, XElement xml) :
			base(xml)
		{
			mStructure = new Structure(protocol, xml);
		}
	}
}
