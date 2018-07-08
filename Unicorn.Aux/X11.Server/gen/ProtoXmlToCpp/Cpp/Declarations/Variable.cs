using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Variable :
		SimpleMember, IReferable
	{
		public VariableDefinition Definition { get; private set; }

		public IType Type { get; set; }

		public Variable(Identifier identifier, IType type) :
			this((Namespace)null, identifier, type)
		{
		}

		internal Variable(Namespace parent, Identifier identifier, IType type) :
			base(parent, identifier)
		{
			Type = type;
		}

		internal Variable(Class parent, Identifier identifier, IType type, bool isStatic, Accessibility accessibility = Accessibility.Default) :
			base(parent, identifier, isStatic, accessibility)
		{
			Type = type;
		}

		public VariableDefinition Define()
		{
			if (Definition != null)
				throw new InvalidOperationException();

			Definition = new VariableDefinition(this);
			return Definition;
		}

		public Reference Refer()
		{
			return new Reference(this);
		}
	}
}
