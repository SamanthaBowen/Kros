using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class SwitchSection
	{
		public bool Breaks { get; set; }

		protected List<Statement> mStatements = new List<Statement>();

		public SwitchSection()
		{
			Breaks = true;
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

		public sealed override string ToString()
		{
			return ToString(null, 0);
		}

		public abstract string ToString(IScope scope, int indent);
	}
}
