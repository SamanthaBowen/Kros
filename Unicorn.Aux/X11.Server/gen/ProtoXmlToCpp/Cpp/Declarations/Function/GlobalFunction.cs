using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalFunction :
		FunctionDeclaration<Namespace>, IGlobalFunctionDeclaration /* TODO: IFunction */
	{
		public GlobalFunction(Identifier identifier, IType returnType) :
			this(null, identifier, returnType)
		{
		}

		public GlobalFunction(Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters) :
			this(null, identifier, returnType, parameters)
		{
		}

		internal GlobalFunction(Namespace parent, Identifier identifier, IType returnType) :
			base(parent, identifier, returnType)
		{
		}

		internal GlobalFunction(Namespace parent, Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters) :
			base(parent, identifier, returnType, parameters)
		{
		}
	}
}
