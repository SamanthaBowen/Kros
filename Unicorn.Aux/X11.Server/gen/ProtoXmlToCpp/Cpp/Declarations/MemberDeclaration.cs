using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class MemberDeclaration :
		Declaration
	{
		public Accessibility Accessibility { get; set; }
		public bool IsStatic { get; set; }

		protected MemberDeclaration(QualifiedIdentifier name, bool isStatic, Accessibility accessibility) :
			base(name)
		{
			IsStatic = isStatic;
			Accessibility = accessibility;
		}
	}
}
