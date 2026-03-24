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
	public class StatementSequence
	{
		private LocalScopeStatement mParent;
		private List<Statement> mStatements;

		public IEnumerable<Statement> Statements
		{
			get
			{
				return mStatements;
			}
		}

		internal StatementSequence(LocalScopeStatement parent)
		{
			mParent = parent;
			mStatements = new List<Statement>();
		}

		internal StatementSequence(LocalScopeStatement parent, IEnumerable<Statement> statements)
		{
			mParent = parent;
			mStatements = new List<Statement>(statements);
		}

		public override string ToString()
		{
			return ToString(null, 0);
		}

		public string ToString(IScope scope, int indent)
		{
			StringBuilder builder = new StringBuilder();

			bool first = true;
			foreach (var statement in mStatements)
			{
				if (first)
					first = false;
				else
					builder.Append('\n');
				builder.Append(statement.ToString(scope, indent));
			}

			return builder.ToString();
		}

		public T AddStatement<T>(T statement)
			where T : Statement
		{
			mStatements.Add(statement);
			// TODO: Assign mParent.
			return statement;
		}

		public ExpressionStatement AddStatement(Expression expression)
		{
			return AddStatement(new ExpressionStatement(expression));
		}

		public Body AddBody()
		{
			return AddStatement(new Body(mParent, mParent.GenerateNextInnerId()));
		}

		public DeclareLocalVariable AddDeclareVariable(Identifier identifier, IType type)
		{
			return AddStatement(new DeclareLocalVariable(mParent, identifier, type));
		}

		public IfElse AddIfElse(Expression condition, Statement trueStatement, Statement falseStatement)
		{
			return AddStatement(new IfElse(condition, trueStatement, falseStatement));
		}

		public Return AddReturn(Expression result)
		{
			return AddStatement(new Return(result));
		}

		public Switch AddSwitch(Expression condition)
		{
			return AddStatement(new Switch(mParent, mParent.GenerateNextInnerId(), condition));
		}

		public Throw AddThrow(Expression exception)
		{
			return AddStatement(new Throw(exception));
		}
	}
}
