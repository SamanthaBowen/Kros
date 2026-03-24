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
	public abstract class SwitchSection
	{
		private Switch mParent;
		protected StatementSequence mStatements;

		public bool Breaks { get; set; }

		protected SwitchSection(Switch parent)
		{
			mParent = parent;
			mStatements = new StatementSequence(mParent);
			Breaks = true;
		}

		public ExpressionStatement AddStatement(Expression expression)
		{
			return mStatements.AddStatement(expression);
		}

		public IfElse AddIfElse(Expression condition, Statement trueStatement, Statement falseStatement)
		{
			return mStatements.AddIfElse(condition, trueStatement, falseStatement);
		}

		public Return AddReturn(Expression result)
		{
			return mStatements.AddReturn(result);
		}

		public Switch AddSwitch(Expression condition)
		{
			return mStatements.AddSwitch(condition);
		}

		public Throw AddThrow(Expression exception)
		{
			return mStatements.AddThrow(exception);
		}

		public sealed override string ToString()
		{
			return ToString(null, 0);
		}

		public abstract string ToString(IScope scope, int indent);
	}
}
