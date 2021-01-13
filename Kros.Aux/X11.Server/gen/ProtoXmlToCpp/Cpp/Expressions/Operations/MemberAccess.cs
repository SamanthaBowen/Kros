using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberAccess :
		Expression
	{
		public Expression Container { get; private set; }
		public IMemberReferable Member { get; private set; }

		public MemberAccess(Expression container, IMemberReferable member)
		{
			Container = container;
			Member = member;
		}

		public override string GetName(IScope scope, Precedence precedence)
		{
			StringBuilder builder = new StringBuilder();

			Precedence containerP = new Precedence(OperatorCategory.SuffixUniaryish, OperandPosition.Unary);

			builder.Append(Container.GetName(scope, containerP)).Append(".");
			builder.Append(Member.Identifier);

			return builder.ToString();
		}
	}
}
