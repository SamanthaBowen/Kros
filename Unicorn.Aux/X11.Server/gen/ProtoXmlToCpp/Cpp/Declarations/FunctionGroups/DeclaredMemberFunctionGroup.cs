using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class DeclaredMemberFunctionGroup :
		FunctionDeclarationGroup<IDeclaredClass, IDeclaredMemberFunctionOverload>, IDeclaredMemberFunctionGroup
	{
		IEnumerable<IMemberFunctionOverload> IFunctionGroup<IMemberFunctionOverload>.Overloads
		{
			get
			{
				return Overloads;
			}
		}

		IEnumerable<IFunctionOverload> IFunctionGroup.Overloads
		{
			get
			{
				return Overloads;
			}
		}

		IEnumerable<IMemberFunctionDeclaration> IFunctionDeclarationGroup<IMemberFunctionDeclaration>.Overloads
		{
			get
			{
				return Overloads;
			}
		}

		internal DeclaredMemberFunctionGroup(IDeclaredClass parent, Identifier identifier) :
			base(parent, identifier)
		{
		}

		internal IDeclaredMemberFunction CreateOverload(IType returnType, bool isStatic, Accessibility accessibility)
		{
			var overload = new DeclaredMemberFunction(Parent, Identifier, returnType, isStatic, accessibility);
			AddOverload(overload);
			return overload;
		}
	}
}
