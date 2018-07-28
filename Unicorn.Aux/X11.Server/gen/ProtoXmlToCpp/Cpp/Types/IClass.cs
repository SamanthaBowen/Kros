using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IClass :
		IType
	{
		// TODO: IMemberVariable GetVariable(Identifier identifier);
		IMemberFunctionGroup GetFunctionGroup(Identifier identifier);
	}
}
