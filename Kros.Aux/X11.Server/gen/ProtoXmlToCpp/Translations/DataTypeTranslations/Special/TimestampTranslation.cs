/*
	ProtoXmlToCpp
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

using System;
using System.Collections.Generic;
using System.Linq;

using Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class TimestampTranslation :
		IDataTypeTranslation<X11.IType, Cpp.IType>
	{
		public ProtocolTranslation Protocol { get; private set; }
		public X11.IType X11Type { get; private set; }
		public Cpp.IType CppType { get; private set; }

		public TimestampTranslation(ProtocolTranslation protocol)
		{
			Protocol = protocol;
			X11Type = Protocol.X11.TypesByName["TIMESTAMP"];
			CppType = protocol.CppEnvironment.StdChronoSteadyClockTimePoint;
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			var innerBody = body.AddBody();
			var localTimestamp = innerBody.AddDeclareVariable("timestamp", Protocol.Cpp.KrosAuxX11.DetailTimestamp).Declaration;

			innerBody.AddStatement(blobReader.Access(Protocol.Cpp.LowProtocol.BlobReaderRead).Call(localTimestamp.Refer()));
			innerBody.AddStatement(inRef.MakeAssign(server.Access(Protocol.Cpp.KrosAuxX11.ServerDeserialize).Call(localTimestamp.Refer())));
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			var timestampExpr = server.Access(Protocol.Cpp.KrosAuxX11.ServerSerialize).Call(outValue);

			body.AddStatement(blobWriter.Access(Protocol.Cpp.LowProtocol.BlobWriterWrite).Call(timestampExpr));
		}
	}
}
