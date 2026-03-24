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
	public class Call :
		Expression
	{
		private List<Expression> mArguments;

		public Expression Function { get; private set; }

		public IEnumerable<Expression> Arguments
		{
			get
			{
				return mArguments;
			}
		}

		public Call(Expression function, IEnumerable<Expression> arguments)
		{
			Function = function;
			mArguments = new List<Expression>(arguments);
		}

		public Call(Expression function, params Expression[] arguments) :
			this(function, (IEnumerable<Expression>)arguments)
		{
		}

		public override string GetName(IScope scope, Precedence precedence)
		{
			StringBuilder builder = new StringBuilder();

			Precedence funcP = new Precedence(OperatorCategory.SuffixUniaryish, OperandPosition.Unary);
			Precedence argP = new Precedence(OperatorCategory.SuffixUniaryish, OperandPosition.Unary);

			builder.Append(Function.GetName(scope, funcP)).Append("(");

			bool first = true;
			foreach (var arg in mArguments)
			{
				if (first)
					first = false;
				else
					builder.Append(", ");

				builder.Append(arg.GetName(scope, argP));
			}

			builder.Append(")");

			return builder.ToString();
		}
	}
}
