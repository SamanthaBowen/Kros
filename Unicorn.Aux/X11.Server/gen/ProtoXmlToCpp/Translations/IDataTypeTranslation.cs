using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public interface IDataTypeTranslation<TX11Type, TCppType>
		where TX11Type : X11.IProtocolType
	{
		TX11Type X11Type { get; }
		TCppType CppType { get; }

		Cpp.Statement MakeReadStatement(Cpp.Expression blob, Cpp.Reference outRef);
		Cpp.Statement MakeWriteStatement(Cpp.Expression blob, Cpp.Expression inValue);
	}
}
