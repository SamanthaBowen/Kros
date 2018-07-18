using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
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
