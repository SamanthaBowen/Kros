using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ConstType :
		IType
	{
		public string Prefix
		{
			get
			{
				if (ElementType.Prefix.Length <= 0)
					return ElementType.Prefix;
				else
					return ElementType.Prefix + " const ";
			}
		}

		// TODO: Simple Prefix and Suffix will probably be wrong.
		public string Suffix
		{
			get
			{
				return ElementType.Suffix;
			}
		}

		public IType ElementType { get; set; }

		public ConstType(IType elementType)
		{
			ElementType = elementType;
		}

		public string GetName(IScope scope = null)
		{
			return GetBaseName(scope) + Prefix + Suffix;
		}

		public string GetBaseName(IScope scope = null)
		{
			if (ElementType.Prefix.Length <= 0)
				return "const " + ElementType.GetBaseName(scope);
			else
				return ElementType.GetBaseName(scope);
		}
	}
}
