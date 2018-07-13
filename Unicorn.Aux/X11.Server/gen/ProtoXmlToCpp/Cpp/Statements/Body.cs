using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Body :
		Statement
	{
		private List<Statement> mStatements;

		public Body()
		{
			mStatements = new List<Statement>();
		}

		public Body(params Statement[] statements)
		{
			mStatements = new List<Statement>(statements);
		}

		public sealed override string ToString(IScope scope, int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("{").Append('\n');

			foreach (var statement in mStatements)
				builder.Append(statement.ToString(scope, indent + 1)).Append('\n');

			builder.Append('\t', indent);
			builder.Append("}");

			return builder.ToString();
		}

		public T AddStatement<T>(T statement)
			where T : Statement
		{
			mStatements.Add(statement);
			return statement;
		}

		public Switch AddSwitch(Expression condition)
		{
			return AddStatement(new Switch(condition));
		}

		public Return AddReturn(Expression result)
		{
			return AddStatement(new Return(result));
		}
	}
}
