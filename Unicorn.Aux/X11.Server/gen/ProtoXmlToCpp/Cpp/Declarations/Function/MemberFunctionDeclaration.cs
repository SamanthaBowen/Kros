using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberFunctionDeclaration :
		FunctionDeclaration<IClassDeclaration>, IMemberFunctionDeclaration
	{
		// TODO: This Type in MemberFunctionDeclaration
		public Accessibility Accessibility { get; set; }
		public bool IsStatic { get; set; }

		internal MemberFunctionDeclaration(IClassDeclaration parent, Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility) :
			base(parent, identifier, returnType)
		{
			Accessibility = accessibility;
			IsStatic = isStatic;
		}

		internal MemberFunctionDeclaration(IClassDeclaration parent, Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters, bool isStatic, Accessibility accessibility) :
			base(parent, identifier, returnType, parameters)
		{
			Accessibility = accessibility;
			IsStatic = isStatic;
		}
	}
}
