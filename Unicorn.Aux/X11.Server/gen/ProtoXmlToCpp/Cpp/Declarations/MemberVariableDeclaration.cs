using System;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberVariableDeclaration :
		MemberDeclaration
	{
		public Type Type { get; set; }

		public MemberVariableDeclaration(Identifier identifier, Type type, bool isStatic, Accessibility accessibility) :
			base(identifier, isStatic, accessibility)
		{
			Type = type;
		}

		public sealed override string ToString(int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append(IsStatic ? "static " : "").Append(Type).Append(" ").Append(Name).Append(";");

			return builder.ToString();
		}
	}
}
