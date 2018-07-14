using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberFunctionDeclarationGroup :
		FunctionDeclarationGroup<IClassDeclaration, IMemberFunctionDeclaration>, IMemberFunctionDeclarationGroup
	{
		internal MemberFunctionDeclarationGroup(IClassDeclaration parent, Identifier identifier) :
			base(parent, identifier)
		{
		}

		internal IMemberFunctionDeclaration CreateOverload(IType returnType, bool isStatic, Accessibility accessibility)
		{
			var overload = new MemberFunctionDeclaration(Parent, Identifier, returnType, isStatic, accessibility);
			AddOverload(overload);
			return overload;
		}
	}
}
