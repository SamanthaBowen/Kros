using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalVariable :
		VariableDeclaration<Namespace>, IGlobalDeclaration /* TODO: Variable? */
	{
		public VariableDefinition Definition
		{
			get
			{
				return mDefinition;
			}
		}

		public GlobalVariable(Identifier identifier, IType type) :
			this(null, identifier, type)
		{
		}

		internal GlobalVariable(Namespace parent, Identifier identifier, IType type) :
			base(parent, identifier, type)
		{
		}

		public new VariableDefinition Define()
		{
			return base.Define();
		}
	}
}
