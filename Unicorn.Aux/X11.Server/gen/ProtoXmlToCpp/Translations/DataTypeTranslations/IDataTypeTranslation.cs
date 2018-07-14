using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public interface IDataTypeTranslation<out TX11Type, out TCppType>
		where TX11Type : X11.IType
        where TCppType : Cpp.IType
	{
		TX11Type X11Type { get; }
		TCppType CppType { get; }

		Cpp.Statement MakeReadStatement(Cpp.Expression blobReader, Cpp.Expression inRef);
		Cpp.Statement MakeWriteStatement(Cpp.Expression blobWriter, Cpp.Expression outValue);
	}
}
