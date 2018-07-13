using System;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class StructTranslation :
		StructoidTranslation<X11.Struct, Cpp.GlobalClass>
	{
		public StructTranslation(ProtocolTranslation protocol, X11.Struct x11) :
			base(protocol, x11, protocol.CppProtocolNamespace.Definition.CreateStruct(protocol.GetCppId(x11)))
		{
			foreach (var member in X11.Members)
				Translate(member);
		}
	}
}
