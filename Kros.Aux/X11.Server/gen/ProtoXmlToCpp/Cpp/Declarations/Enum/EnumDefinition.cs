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
using System.Text;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class EnumDefinition
	{
		private IEnumDeclaration mDeclaration;
		private List<EnumValue> mValues = new List<EnumValue>();

		public IEnumerable<EnumValue> Values
		{
			get
			{
				return mValues;
			}
		}

		internal EnumDefinition(IEnumDeclaration declaration)
		{
			mDeclaration = declaration;
		}

		public EnumValue AddValue(Identifier name, int value)
		{
			var enumValueDef = new EnumValue(mDeclaration, name, value);

			mValues.Add(enumValueDef);
			return enumValueDef;
		}

		public EnumValue AddValue(KeyValuePair<Identifier, int> enumValue)
		{
			return AddValue(enumValue.Key, enumValue.Value);
		}

		public void AddValues(IEnumerable<KeyValuePair<Identifier, int>> enumValues)
		{
			foreach (var enumValue in enumValues)
				AddValue(enumValue);
		}
	}
}
