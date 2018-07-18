using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class DeclaredMemberVariable :
	MemberVariableDeclaration, IDeclaredMemberVariable
	{
		internal DeclaredMemberVariable(IDeclaredClass parent, Identifier identifier, IType type, bool isStatic, Accessibility accessibility) :
			base(parent, identifier, type, isStatic, accessibility)
		{
		}
	}
}
