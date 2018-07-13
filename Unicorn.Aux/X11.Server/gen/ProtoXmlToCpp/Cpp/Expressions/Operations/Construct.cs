using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Construct :
		Expression
	{
		private List<Expression> mArguments;

		public IType Type { get; private set; }

		public IEnumerable<Expression> Arguments
		{
			get
			{
				return mArguments;
			}
		}

		public Construct(IType type, IEnumerable<Expression> arguments)
		{
			Type = type;
			mArguments = new List<Expression>(arguments);
		}

		public Construct(IType type, params Expression[] arguments) :
			this(type, (IEnumerable<Expression>)arguments)
		{
		}

		public override string GetName(IScope scope, Precedence precedence)
		{
			StringBuilder builder = new StringBuilder();

			Precedence argP = new Precedence(OperatorCategory.SuffixUniaryish, OperandPosition.Unary);

			if (Type.Prefix.Length <= 0)
				builder.Append(Type.GetName(scope));
			else
				builder.Append("(").Append(Type.GetName(scope)).Append(")");

			builder.Append("(");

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
