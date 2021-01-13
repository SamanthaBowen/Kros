using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalFunctionGroup :
		FunctionDeclarationGroup<Namespace, IGlobalFunctionOverload>, IFunctionGroup<IGlobalFunctionOverload>
	{
		IEnumerable<IFunctionOverload> IFunctionGroup.Overloads
		{
			get
			{
				return Overloads;
			}
		}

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

		internal GlobalFunctionTemplate CreateTemplateOverload(IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters)
		{
			var overload = new GlobalFunctionTemplate(Parent, Identifier, templateParameters);
			AddOverload(overload);
			return overload;
		}
	}
}
