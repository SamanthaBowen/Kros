using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberFunctionGroup :
		FunctionGroup<IDeclaredClass, IMemberFunctionDeclaration>, IReferable
	{
		internal MemberFunctionGroup(IDeclaredClass parent, Identifier identifier) :
			base(parent, identifier)
		{
		}

		internal DeclaredMemberFunction CreateOverload(IType returnType)
		{
			var overload = new DeclaredMemberFunction(Parent, Identifier, returnType);
			AddOverload(overload);
			return overload;
		}
	}
}
