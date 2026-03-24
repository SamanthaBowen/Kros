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
	public class FunctionDefinition
	{
		private IFunctionDeclaration mDeclaration;

		public Body Body { get; private set; }

		internal FunctionDefinition(IFunctionDeclaration declaration)
		{
			mDeclaration = declaration;
			Body = new Body(mDeclaration, 0);
		}

		/* TODO:
		public sealed override string ToString(int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append(ReturnType).Append(" ").Append(Name).Append("(");

			bool first = true;
			foreach (var parameter in mParameters)
			{
				if (first)
					first = false;
				else
					builder.Append(", ");

				builder.Append(parameter);
			}

			builder.Append(")").Append('\n');

			builder.Append(Body.ToString(indent));

			return builder.ToString();
		}
		*/
	}
}
