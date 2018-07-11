using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalClass :
		ClassDeclaration<Namespace>, IGlobalDeclaration, IDeclaredClass
	{
		public string Prefix
		{
			get
			{
				return "";
			}
		}

		public string Suffix
		{
			get
			{
				return "";
			}
		}

		public GlobalClass(Identifier identifier, ClassType classType = ClassType.Class) :
			this(null, identifier, classType)
		{
		}

		internal GlobalClass(Namespace parent, Identifier identifier, ClassType classType = ClassType.Class) :
			base(parent, identifier, classType)
		{
		}

		public string GetBaseName(IScope scope = null)
		{
			return GetName(scope);
		}
	}
}
