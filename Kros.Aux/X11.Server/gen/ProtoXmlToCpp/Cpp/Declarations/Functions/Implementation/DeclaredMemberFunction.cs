using System;
using System.Collections.Generic;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class DeclaredMemberFunction :
		MemberFunctionDeclaration, IDeclaredMemberFunction
	{
		internal DeclaredMemberFunction(IClassDeclaration parent, Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility) :
			base(parent, identifier, returnType, isStatic, accessibility)
		{
		}
	}
}
