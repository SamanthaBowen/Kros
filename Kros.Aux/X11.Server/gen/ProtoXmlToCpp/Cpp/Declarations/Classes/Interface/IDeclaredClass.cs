using System;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IDeclaredClass :
		IClassDeclaration, IClass
	{
		new
		IClassDefinition
		<
			DeclaredMemberClass,
			DeclaredMemberEnum,
			IDeclaredMemberVariable,
			IDeclaredMemberFunction,
			IDeclaredMemberFunctionTemplate,
			IDeclaredMemberFunctionGroup
		>
		Definition { get; }

		new IDeclaredMemberVariable GetVariable(Identifier identifier);
		new IDeclaredMemberFunctionGroup GetFunctionGroup(Identifier identifier);
	}
}
