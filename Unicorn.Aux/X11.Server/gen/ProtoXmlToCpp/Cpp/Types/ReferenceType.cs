using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ReferenceType :
		IType
	{
		public string Prefix
		{
			get
			{
				return ElementType.Prefix + "&";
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

		public ReferenceType(IType elementType)
		{
			ElementType = elementType;
		}

		public string GetName(IScope scope = null)
		{
			return GetBaseName(scope) + Prefix + Suffix;
		}

		public string GetBaseName(IScope scope = null)
		{
			return ElementType.GetBaseName(scope);
		}
	}
}
