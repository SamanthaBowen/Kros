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

using Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class Pregenerated
	{
		private Cpp.Environment mEnvironment;

		public PregeneratedKrosAuxColors KrosAuxColors { get; private set; }
		public PregeneratedKrosAuxX11 KrosAuxX11 { get; private set; }

		public PregeneratedLowProtocol LowProtocol
		{
			get
			{
				return KrosAuxX11.LowProtocol;
			}
		}

		public Namespace Protocol
		{
			get
			{
				return KrosAuxX11.Protocol;
			}
		}

		public Pregenerated(Cpp.Environment environment)
		{
			mEnvironment = environment;

			var ua = new Namespace("Kros").Define().CreateNamespace("Aux");
			ua.Define();
			KrosAuxX11 = new PregeneratedKrosAuxX11(mEnvironment, ua);
			KrosAuxColors = new PregeneratedKrosAuxColors(mEnvironment, ua);
		}
	}

	public class PregeneratedKrosAuxColors
	{
		public readonly Namespace Namespace;

		public readonly GlobalClassTemplate Rgb;

		internal PregeneratedKrosAuxColors(Cpp.Environment env, Namespace krosAux)
		{
			Namespace = krosAux.Definition.CreateNamespace("Colors");
			Namespace.Define();
			Rgb = Namespace.Definition.CreateClassTemplate("Rgb", new KeyValuePair<Identifier, ITemplateParameterType>("T", new TypenameType()));
		}
	}

	public class PregeneratedKrosAuxX11
	{
		public readonly Namespace Namespace;

		public PregeneratedLowProtocol LowProtocol { get; private set; }
		public PregeneratedShapes Shapes { get; private set; }

		public readonly GlobalClass DetailHost;
		public readonly GlobalClass DetailTimestamp;

		public readonly GlobalClass Server;
		public readonly IDeclaredMemberFunctionGroup ServerSerialize;
		public readonly IDeclaredMemberFunctionGroup ServerDeserialize;

		public readonly GlobalClass KeyCode;
		public readonly GlobalClass KeySymbol;
		public readonly GlobalClass Point;
		public readonly GlobalClass PointerButton;
		public readonly GlobalClass TimedPoint;

		public readonly Namespace Protocol;
		public readonly GlobalClass ProtocolRequest;
		public readonly GlobalClass ProtocolResponse;
		public readonly GlobalClass ProtocolReply;
		public readonly GlobalClass ProtocolEvent;
		public readonly GlobalClassTemplate ProtocolAlternative;

		internal PregeneratedKrosAuxX11(Cpp.Environment env, Namespace krosAux)
		{
			Namespace = krosAux.Definition.CreateNamespace("X11");
			Namespace.Define();

			var detail = Namespace.Definition.CreateNamespace("detail");
			detail.Define();

			DetailHost = detail.Definition.CreateStruct("Host");
			DetailTimestamp = detail.Definition.CreateClass("Timestamp");

			Server = Namespace.Definition.CreateClass("Server");
			Server.Define();
			Server.Definition.CreateFunction("Serialize", DetailTimestamp);
			Server.Definition.CreateFunction("Deserialize", env.StdChronoSteadyClockTimePoint);
			ServerSerialize = Server.GetFunctionGroup("Serialize");
			ServerDeserialize = Server.GetFunctionGroup("Deserialize");

			KeyCode = Namespace.Definition.CreateClass("KeyCode");
			KeySymbol = Namespace.Definition.CreateClass("KeySymbol");
			Point = Namespace.Definition.CreateClass("Point");
			PointerButton = Namespace.Definition.CreateClass("PointerButton");
			TimedPoint = Namespace.Definition.CreateClass("TimedPoint");

			LowProtocol = new PregeneratedLowProtocol(env, Namespace);

			Protocol = Namespace.Definition.CreateNamespace("Protocol");
			Protocol.Define();
			ProtocolRequest = Protocol.Definition.CreateClass("Request");
			ProtocolResponse = Protocol.Definition.CreateClass("Response");
			ProtocolReply = Protocol.Definition.CreateClass("Reply");
			ProtocolEvent = Protocol.Definition.CreateClass("Event");

			ProtocolAlternative =
				Protocol.Definition.CreateClassTemplate
				(
					"Alternative", ClassType.Class,
					new KeyValuePair<Identifier, ITemplateParameterType>("TClass", new TypenameType()),
					new KeyValuePair<Identifier, ITemplateParameterType>("TAltEnum", new TypenameType())
				);

			Shapes = new PregeneratedShapes(env, Namespace);
		}
	}

	public class PregeneratedLowProtocol
	{
		public readonly Namespace Namespace;

		public readonly GlobalClass BlobReader;
		public readonly IMemberFunctionGroup BlobReaderRead;

		public readonly GlobalClass BlobWriter;
		public readonly IMemberFunctionGroup BlobWriterWrite;

		internal PregeneratedLowProtocol(Cpp.Environment env, Cpp.Namespace x11)
		{
			Namespace = x11.Definition.CreateNamespace("LowProtocol");
			Namespace.Define();

			BlobReader = Namespace.Definition.CreateClass("BlobReader");
			BlobReader.Define();
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Bool.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Char.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Int8.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Int16.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Int32.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Int64.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.UInt8.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.UInt16.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.UInt32.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.UInt64.MakeReferenceType()));
			BlobReaderRead = BlobReader.GetFunctionGroup("Read");

			BlobWriter = Namespace.Definition.CreateClass("BlobWriter");
			BlobWriter.Define();
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Bool));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Char));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Int8));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Int16));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Int32));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Int64));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.UInt8));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.UInt16));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.UInt32));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.UInt64));
			BlobWriterWrite = BlobWriter.GetFunctionGroup("Write");
		}
	}

	public class PregeneratedShapes
	{
		public readonly Namespace Namespace;

		public readonly GlobalClass Arc;
		public readonly GlobalClass Rectangle;
		public readonly GlobalClass Segment;

		internal PregeneratedShapes(Cpp.Environment env, Cpp.Namespace x11)
		{
			Namespace = x11.Definition.CreateNamespace("Shapes");
			Namespace.Define();

			Arc = Namespace.Definition.CreateClass("Arc");
			Rectangle = Namespace.Definition.CreateClass("Rectangle");
			Segment = Namespace.Definition.CreateClass("Segment");
		}
	}
}
