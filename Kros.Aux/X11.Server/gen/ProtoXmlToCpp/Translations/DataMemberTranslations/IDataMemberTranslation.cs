using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public interface IDataMemberTranslation
	{
		X11.Member X11Member { get; }

		void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inStructRef);
		void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outStructValue);
	}

	public interface IDataMemberTranslation<out TX11Member> :
		IDataMemberTranslation
		where TX11Member : X11.Member
	{
		new TX11Member X11Member { get; }
	}
}
