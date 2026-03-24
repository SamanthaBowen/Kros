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
using System.Text;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class IfElse :
		Statement
	{
		public Expression Condition { get; private set; }
		public Statement TrueStatement { get; private set; }
		public Statement FalseStatement { get; private set; }

		public IfElse(Expression condition, Statement trueStatement, Statement falseStatement = null)
		{
			Condition = condition;
			TrueStatement = trueStatement;
			FalseStatement = falseStatement;
		}

		public sealed override string ToString(IScope scope, int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			AppendIfCondition(builder, scope);
			AppendRemaining(builder, scope, indent);

			return builder.ToString();
		}

		private StringBuilder AppendIfCondition(StringBuilder builder, IScope scope)
		{
			return builder.Append("if (").Append(Condition.GetName(scope)).Append(")").Append('\n');
		}

		private StringBuilder AppendRemaining(StringBuilder builder, IScope scope, int indent)
		{
			if (TrueStatement is Body)
				builder.Append(TrueStatement.ToString(scope, indent));
			else
				builder.Append(TrueStatement.ToString(scope, indent + 1));

			builder.Append('\n');

			// TODO: Solve dangling else program.
			if (FalseStatement != null)
			{
				builder.Append('\t', indent);

				builder.Append("else");

				if (FalseStatement is IfElse)
				{
					var elseIf = (IfElse)FalseStatement;

					elseIf.AppendIfCondition(builder, scope);
					elseIf.AppendRemaining(builder, scope, indent);
				}
				else
				{
					builder.Append('\n');

					if (FalseStatement is Body)
						builder.Append(FalseStatement.ToString(scope, indent));
					else
						builder.Append(FalseStatement.ToString(scope, indent + 1));
				}
			}

			return builder;
		}
	}
}
