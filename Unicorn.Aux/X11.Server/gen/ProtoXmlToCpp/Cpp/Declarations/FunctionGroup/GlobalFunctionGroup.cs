using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalFunctionGroup :
		FunctionGroup<Namespace, IGlobalFunctionDeclaration>, IReferable
	{
		internal GlobalFunctionGroup(Namespace parent, Identifier identifier) :
			base(parent, identifier)
		{
		}

		internal GlobalFunction CreateOverload(IType returnType)
		{
			var overload = new GlobalFunction(Parent, Identifier, returnType);
			AddOverload(overload);
			return overload;
		}
	}
}
