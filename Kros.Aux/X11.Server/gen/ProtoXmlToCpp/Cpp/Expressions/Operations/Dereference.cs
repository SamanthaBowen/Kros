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
	public class Dereference :
		Expression
	{
		public Expression Pointer { get; private set; }

		public Dereference(Expression pointer)
		{
			Pointer = pointer;
		}

		public override string GetName(IScope scope, Precedence precedence)
		{
			StringBuilder builder = new StringBuilder();
			Precedence pointerP = new Precedence(OperatorCategory.PrefixUnaryish, OperandPosition.Unary);

			builder.Append("*").Append(Pointer.GetName(scope, pointerP));

			return builder.ToString();
		}
	}
}
