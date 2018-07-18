using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class DeclareLocalVariable :
		DeclareLocal<ILocalVariable>
	{
		public Identifier Identifier
		{
			get
			{
				return Declaration.Identifier;
			}
		}

		public IType Type
		{
			get
			{
				return Declaration.Type;
			}
		}

		internal DeclareLocalVariable(LocalScopeStatement parent, Identifier identifier, IType type) :
			base(parent, new LocalVariable(parent, identifier, type))
		{
		}

		public override string ToString(IScope scope, int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append(Type.GetBaseName(scope)).Append(" ").Append(Type.Prefix);
			builder.Append(Identifier).Append(Type.Suffix).Append(";");

			return builder.ToString();
		}
	}
}
