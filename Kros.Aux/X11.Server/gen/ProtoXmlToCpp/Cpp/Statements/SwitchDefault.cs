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
using System.Text;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class SwitchDefault :
		SwitchSection
	{
		internal SwitchDefault(Switch parent) :
			base(parent)
		{
		}

		public override string ToString(IScope scope, int indent)
		{
			var builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("default:");

			if (mStatements.Statements.Any())
				builder.Append('\n').Append(mStatements.ToString(scope, indent + 1));

			if (Breaks)
				builder.Append('\n').Append(new Break().ToString(scope, indent + 1));

			return builder.ToString();
		}
	}
}
