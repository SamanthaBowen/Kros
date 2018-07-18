using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Body :
		LocalScopeStatement
	{
		private StatementSequence mStatements;

		internal Body(INameableScope parent, uint id) :
			base(parent, id)
		{
			mStatements = new StatementSequence(this);
		}

		internal Body(INameableScope parent, uint id, params Statement[] statements) :
			base(parent, id)
		{
			mStatements = new StatementSequence(this, statements);
		}

		public sealed override string ToString(IScope scope, int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("{").Append('\n');

			if (mStatements.Statements.Any())
				builder.Append(mStatements.ToString(scope, indent + 1)).Append('\n');

			builder.Append('\t', indent);
			builder.Append("}");

			return builder.ToString();
		}

		/*
		public T AddStatement<T>(T statement)
			where T : Statement
		{
			return mStatements.AddStatement(statement);
		}
		*/

		public ExpressionStatement AddStatement(Expression expression)
		{
			return mStatements.AddStatement(expression);
		}

		public Body AddBody()
		{
			return mStatements.AddBody();
		}

		public DeclareLocalVariable AddDeclareVariable(Identifier identifier, IType type)
		{
			return mStatements.AddDeclareVariable(identifier, type);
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
	}
}
