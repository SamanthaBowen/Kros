using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class MemberDeclaration
	{
		public Accessibility Accessibility { get; set; }
		public bool IsStatic { get; set; }
		public Identifier Name { get; set; }

		protected MemberDeclaration(Identifier name, bool isStatic, Accessibility accessibility)
		{
			Name = name;
			IsStatic = isStatic;
			Accessibility = accessibility;
		}

		public sealed override string ToString()
		{
			return ToString(0);
		}

		public abstract string ToString(int indent);
	}
}
