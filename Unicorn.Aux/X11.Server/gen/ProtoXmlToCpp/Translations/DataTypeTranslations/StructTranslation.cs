using System;
using System.Collections.Generic;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class StructTranslation :
		StructoidTranslation<X11.Struct, Cpp.GlobalClass>,
		IDataTypeTranslation<X11.Struct, Cpp.GlobalClass>
	{
		public StructTranslation(ProtocolTranslation protocol, X11.Struct x11) :
			base(protocol, x11, protocol.Cpp.Protocol.Definition.CreateStruct(protocol.GetCppId(x11)))
		{
			TranslateMembers();
		}
	}
}
