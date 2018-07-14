using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IDeclaredClass :
		IClassDeclaration, IClass
	{
		new
		IClassDefinition
		<
			DeclaredMemberClass,
			DeclaredMemberEnum,
			DeclaredMemberVariable,
			IDeclaredMemberFunction,
			IDeclaredMemberFunctionTemplate,
			IDeclaredMemberFunctionGroup
		>
		Definition { get; }
	}
}
