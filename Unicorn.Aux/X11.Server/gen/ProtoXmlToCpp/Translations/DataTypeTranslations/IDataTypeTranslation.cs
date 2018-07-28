using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public interface IDataTypeTranslation<out TX11Type, out TCppType>
		where TX11Type : X11.IType
        where TCppType : Cpp.IType
	{
		ProtocolTranslation Protocol { get; }
		TX11Type X11Type { get; }
		TCppType CppType { get; }

		void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef);
		void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue);
	}
}
