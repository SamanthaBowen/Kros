using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class Statement
	{
		public static implicit operator Statement(Expression expression)
		{
			return new ExpressionStatement(expression);
		}

		public sealed override string ToString()
		{
			return ToString(null, 0);
		}

		public abstract string ToString(IScope scope, int indent);
	}
}
