using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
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
