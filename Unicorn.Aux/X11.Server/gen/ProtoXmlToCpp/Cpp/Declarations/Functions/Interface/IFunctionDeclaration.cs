using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IFunctionDeclaration :
		IDeclaration, INameableScope
	{
		IType ReturnType { get; set; }
		IEnumerable<Parameter> Parameters { get; }
		FunctionDefinition Definition { get; }

		Parameter AddParameter(Identifier identifier, IType type);

		FunctionDefinition Define();
	}
}
