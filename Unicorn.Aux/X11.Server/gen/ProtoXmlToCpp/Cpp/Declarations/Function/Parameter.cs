using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Parameter :
		IReferable
	{
		public Identifier Identifier { get; set; }
		public IType Type { get; set; }

		internal Parameter(Identifier identifier, IType type)
		{
			Identifier = identifier;
			Type = type;
		}

		public string GetName(IScope scope = null)
		{
			// TODO: Use scope.

			return Identifier;
		}

		public Reference Refer()
		{
			return new Reference(this);
		}
	}
}
