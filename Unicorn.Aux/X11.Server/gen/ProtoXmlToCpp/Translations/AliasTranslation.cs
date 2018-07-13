using System;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class AliasTranslation
	{
		public ProtocolTranslation Protocol { get; private set; }
		public X11.TypeAlias X11 { get; private set; }
		public Cpp.GlobalClass Cpp { get; private set; }

		internal AliasTranslation(ProtocolTranslation protocol, X11.TypeAlias x11)
		{
			Protocol = protocol;
			X11 = x11;
			Cpp = protocol.Cpp.Definition.CreateStruct(protocol.GetCppId(x11));

			Cpp.Define().CreateVariable("Data", protocol.ToCpp(x11.Alias));
		}
	}
}
