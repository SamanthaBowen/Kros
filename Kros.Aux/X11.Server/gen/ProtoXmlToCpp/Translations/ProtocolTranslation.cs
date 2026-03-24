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
	public class ProtocolTranslation
	{
		private static string FirstUpperRestLower(string str)
		{
			return str.Substring(0, 1).ToUpperInvariant() + str.Substring(1).ToLowerInvariant();
		}

		private Dictionary<X11.IType, IDataTypeTranslation<X11.IType, Cpp.IType>> mDataTypeTranslations =
			new Dictionary<X11.IType, IDataTypeTranslation<X11.IType, IType>>();

		private Dictionary<X11.IType, Cpp.IType> mOverridenTypes = new Dictionary<X11.IType, Cpp.IType>();
		private Dictionary<X11.IType, Cpp.Identifier> mOverridenTypeIds = new Dictionary<X11.IType, Identifier>();
		private Dictionary<X11.RequestType, Cpp.IType> mRequestTypes = new Dictionary<X11.RequestType, Cpp.IType>();
		private Dictionary<X11.EventType, Cpp.IType> mEventTypes = new Dictionary<X11.EventType, Cpp.IType>();

		public X11.Protocol X11 { get; private set; }
		public Cpp.Environment CppEnvironment { get; private set; } = new Cpp.Environment();
		public Pregenerated Cpp { get; private set; }
		public Cpp.GlobalEnum CppMajorOpcode { get; private set; }
		public Cpp.GlobalFunction CppMajorOpcodeToString { get; private set; }
		public Cpp.GlobalEnum CppResponseType { get; private set; }
		public Cpp.GlobalFunction CppResponseTypeToString { get; private set; }

		public ProtocolTranslation(X11.Protocol x11)
		{
			Cpp = new Pregenerated(CppEnvironment);

			X11 = x11;

			AddX11Primitive(x11.PrimitivesByName["void"], CppEnvironment.UInt8);
			AddX11Primitive(x11.PrimitivesByName["char"], CppEnvironment.Char);
			AddX11Primitive(x11.PrimitivesByName["BOOL"], CppEnvironment.Bool);
			AddX11Primitive(x11.PrimitivesByName["BYTE"], CppEnvironment.UInt8);
			AddX11Primitive(x11.PrimitivesByName["INT8"], CppEnvironment.Int8);
			AddX11Primitive(x11.PrimitivesByName["INT16"], CppEnvironment.Int16);
			AddX11Primitive(x11.PrimitivesByName["INT32"], CppEnvironment.Int32);
			AddX11Primitive(x11.PrimitivesByName["CARD8"], CppEnvironment.UInt8);
			AddX11Primitive(x11.PrimitivesByName["CARD16"], CppEnvironment.UInt16);
			AddX11Primitive(x11.PrimitivesByName["CARD32"], CppEnvironment.UInt32);

			AddSimpleDataTypeTranslation(x11.TypesByName["CHAR2B"], CppEnvironment.Char16, BlobIoMethod.Direct);
			AddSpecialCase(new StringTranslation(this)); // STR struct

			AddOverride(x11.TypesByName["BOOL32"], CppEnvironment.Bool);

			AddSimpleDataTypeTranslation(x11.TypesByName["ARC"], Cpp.KrosAuxX11.Shapes.Arc, BlobIoMethod.Direct);
			AddSimpleDataTypeTranslation(x11.TypesByName["BUTTON"], Cpp.KrosAuxX11.PointerButton, BlobIoMethod.Direct);
			AddSimpleDataTypeTranslation(x11.TypesByName["HOST"], Cpp.KrosAuxX11.DetailHost, BlobIoMethod.Direct);
			AddSimpleDataTypeTranslation(x11.TypesByName["KEYCODE"], Cpp.KrosAuxX11.KeyCode, BlobIoMethod.Direct);
			AddSimpleDataTypeTranslation(x11.TypesByName["KEYSYM"], Cpp.KrosAuxX11.KeySymbol, BlobIoMethod.Direct);
			AddSimpleDataTypeTranslation(x11.TypesByName["POINT"], Cpp.KrosAuxX11.Point, BlobIoMethod.Direct);
			AddSimpleDataTypeTranslation(x11.TypesByName["RECTANGLE"], Cpp.KrosAuxX11.Shapes.Rectangle, BlobIoMethod.Direct);
			AddSimpleDataTypeTranslation(x11.TypesByName["RGB"], Cpp.KrosAuxColors.Rgb.MakeInstance(CppEnvironment.UInt16), BlobIoMethod.Direct);
			AddSimpleDataTypeTranslation(x11.TypesByName["SEGMENT"], Cpp.KrosAuxX11.Shapes.Segment, BlobIoMethod.Direct);
			AddSimpleDataTypeTranslation(x11.TypesByName["TIMECOORD"], Cpp.KrosAuxX11.TimedPoint, BlobIoMethod.StaticWithServer);

			AddSpecialCase(new Bool32Translation(this)); // BOOL32 alias
			AddSpecialCase(new TimestampTranslation(this)); // TIMESTAMP alias

			// Unused outside of setup, which is manually written anyway.
			AddSpecialCase(x11.TypesByName["DEPTH"], null);
			AddSpecialCase(x11.TypesByName["FORMAT"], null);
			AddSpecialCase(x11.TypesByName["SCREEN"], null);
			AddSpecialCase(x11.TypesByName["VISUALTYPE"], null);
			AddSpecialCase(x11.TypesByName["SetupRequest"], null);
			AddSpecialCase(x11.TypesByName["SetupFailed"], null);
			AddSpecialCase(x11.TypesByName["SetupAuthenticate"], null);
			AddSpecialCase(x11.TypesByName["Setup"], null);

			// TODO: Wait, this will not work.
			AddSpecialCase(x11.TypesByName["ClientMessageData"], null);

			// TODO: Override VisualId (uint32) -> Visual*
			// TODO: Override VisualType -> Visual* (but with a constructing deserialization)

			mOverridenTypeIds.Add(x11.TypesByName["SetupRequest"], "SetupRequest");
			mOverridenTypeIds.Add(x11.TypesByName["SetupFailed"], "SetupFailed");
			mOverridenTypeIds.Add(x11.TypesByName["SetupAuthenticate"], "SetupAuthenticate");
			mOverridenTypeIds.Add(x11.TypesByName["Setup"], "Setup");
			mOverridenTypeIds.Add(x11.TypesByName["CW"], "WindowAttributeMask");
			// TODO: Overriden Member Ids

			TranslateRegularTypes();

			foreach (var requestType in X11.RequestTypes)
			{
				try
				{
					TranslateType(requestType);
				}
				catch (NotImplementedException)
				{
					Console.WriteLine
					(
						"// Generating Request Type {0} ({1}) requires features not yet implemented.",
						requestType.Name, requestType.MajorOpcode
					);
				}
			}

			foreach (var eventType in X11.EventTypes)
				TranslateType(eventType);

			TranslateMajorOpcodeEnum();
			TranslateResponseTypeEnum();
		}

		private void AddX11Primitive(X11.Primitive x11, Cpp.Primitive cpp)
		{
			AddSimpleDataTypeTranslation(x11, cpp, BlobIoMethod.Direct);
		}

		private void AddSimpleDataTypeTranslation(X11.IType x11, Cpp.IType cpp, BlobIoMethod blobIoMethod)
		{
			mDataTypeTranslations.Add(x11, new SimpleDataTypeTranslation(this, x11, cpp, blobIoMethod));
		}

		private void AddSpecialCase(X11.IType type, IDataTypeTranslation<X11.IType, Cpp.IType> translation)
		{
			if ((translation != null) && (type != translation.X11Type))
				throw new InvalidOperationException();

			mDataTypeTranslations.Add(type, translation);
		}

		private void AddSpecialCase(IDataTypeTranslation<X11.IType, Cpp.IType> translation)
		{
			mDataTypeTranslations.Add(translation.X11Type, translation);
		}

		private void AddOverride(X11.IType x11, Cpp.IType cpp)
		{
			mOverridenTypes.Add(x11, cpp);
		}

		private void TranslateRegularTypes()
		{
			foreach (var type in X11.NonprimitiveTypes)
				TranslateType(type);
		}

		private void TranslateType(X11.IType type)
		{
			if (mDataTypeTranslations.ContainsKey(type))
				return;

			if (type is X11.Struct)
			{
				Console.WriteLine("Unoverriden Regular Struct: " + type.Name);

				TranslateType((X11.Struct)type);
			}
			else if (type is X11.TypeAlias)
				TranslateType((X11.TypeAlias)type);
			else if (type is X11.Union)
				TranslateType((X11.Union)type);
			else if (type is X11.XidOriginalType)
				TranslateType((X11.XidOriginalType)type);
			else if (type is X11.XidUnion)
				TranslateType((X11.XidUnion)type);
			else if (type is X11.Enum)
				TranslateType((X11.Enum)type);
			else
				throw new NotImplementedException();
		}

		private void TranslateType(X11.Struct x11)
		{
			mDataTypeTranslations.Add(x11, new StructTranslation(this, x11));
		}

		private void TranslateType(X11.TypeAlias x11)
		{
			mDataTypeTranslations.Add(x11, new AliasTranslation(this, x11));
		}

		private void TranslateType(X11.Union x11)
		{
			if (!mDataTypeTranslations.ContainsKey(x11))
				throw new NotImplementedException();
		}

		private void TranslateType(X11.XidOriginalType x11)
		{
			mDataTypeTranslations.Add(x11, new XidTypeTranslation(this, x11));
		}

		private void TranslateType(X11.XidUnion x11)
		{
			mDataTypeTranslations.Add(x11, new XidTypeTranslation(this, x11));
		}

		private void TranslateType(X11.Enum x11)
		{
			mDataTypeTranslations.Add(x11, new EnumTranslation(this, x11));
		}

		private Cpp.GlobalClass TranslateType(X11.RequestType x11)
		{
			var cpp = new Translations.RequestTypeTranslation(this, x11).CppType;
			mRequestTypes.Add(x11, cpp);

			return cpp;
		}

		private Cpp.GlobalClass TranslateType(X11.EventType x11)
		{
			if (x11 is X11.EventOriginalType)
				return TranslateType((X11.EventOriginalType)x11);
			else
				return TranslateType((X11.EventTypeAlias)x11);
		}

		private Cpp.GlobalClass TranslateType(X11.EventOriginalType x11)
		{
			var cpp = new Translations.EventOriginalTypeTranslation(this, x11).CppType;
			mEventTypes.Add(x11, cpp);

			return cpp;
		}

		private Cpp.GlobalClass TranslateType(X11.EventTypeAlias x11)
		{
			var cpp = new Translations.EventTypeAliasTranslation(this, x11).CppType;
			mEventTypes.Add(x11, cpp);

			return cpp;
		}

		private Cpp.GlobalEnum TranslateMajorOpcodeEnum()
		{
			var requestTypes = X11.RequestTypes;

			Func<Cpp.SwitchDefault, Cpp.Parameter, Cpp.Statement> defaultStatementFunc =
				(sd, obj) =>
					sd.AddIfElse
					(
						CppEnvironment.UInt8.Construct(obj.Refer()).MakeLessThanOrEquals(127),
						new Return("Unknown(" + CppEnvironment.StdToString.Refer().Call(CppEnvironment.Int.Construct(obj.Refer())) + ")"),
						new Return("Extension(" + CppEnvironment.StdToString.Refer().Call(CppEnvironment.Int.Construct(obj.Refer())) + ")")
					);

			Cpp.GlobalFunction toString;
			CppMajorOpcode =
				CreateEnumClass
				(
					"MajorOpcode",
					requestTypes.Select((x) => new KeyValuePair<Identifier, int>(GetCppId(x), x.MajorOpcode)),
					defaultStatementFunc,
					out toString
				);
			CppMajorOpcodeToString = toString;
			return CppMajorOpcode;
		}

		private Cpp.GlobalEnum TranslateResponseTypeEnum()
		{
			KeyValuePair<Identifier, int>[] builtins =
				new KeyValuePair<Identifier, int>[2]
				{
					new KeyValuePair<Identifier, int>("Error", 0),
					new KeyValuePair<Identifier, int>("Reply", 1)
				};

			var events = X11.EventTypes.ToDictionary((x) => GetCppId(x), (x) => (int)x.ResponseType);

			Cpp.GlobalFunction toString;
			CppResponseType =
				CreateEnumClass
				(
					"ResponseType",
					builtins.Union(events),
					/* TODO: Default Statement */ null,
					out toString
				);
			CppResponseTypeToString = toString;
			return CppResponseType;
		}

		private Cpp.GlobalEnum CreateEnumClass
		(
			Identifier enumName, IEnumerable<KeyValuePair<Identifier, int>> values, Func<SwitchDefault, Parameter, Statement> defaultStatementFunc,
			out Cpp.GlobalFunction toString
		)
		{
			var enumCpp = Cpp.KrosAuxX11.Namespace.Definition.CreateEnumClass(enumName, CppEnvironment.GetEnumAutoUnderlyingType(values.Min((x) => x.Value), values.Max((x) => x.Value)));
			enumCpp.Define(values.OrderBy((x) => x.Value));

			toString =
				Cpp.KrosAuxX11.Namespace.Definition.CreateFunction("to_string", CppEnvironment.StdString);
			var toStringObjParam = toString.AddParameter("obj", enumCpp);

			var toStringDef = toString.Define();
			var switch_ = toStringDef.Body.AddSwitch(toStringObjParam.Refer());

			foreach (var value in enumCpp.Definition.Values)
			{
				var case_ = switch_.AddCase(value.Refer());
				case_.AddReturn(new Cpp.Literal(value.Identifier));
			}

			if (defaultStatementFunc != null)
				defaultStatementFunc(switch_.AddDefault(), toStringObjParam);

			return enumCpp;
		}

		public IDataTypeTranslation<X11.IType, Cpp.IType> GetTranslation(X11.IType x11Type)
		{
			IDataTypeTranslation<X11.IType, Cpp.IType> translation;

			if (mDataTypeTranslations.TryGetValue(x11Type, out translation))
			{
				if (translation == null)
					throw new NotSupportedException();

				return translation;
			}
			//else if (x11Type is X11.RequestType)
			//	return mDataTypeTranslations[x11Type];
			else
				throw new NotSupportedException();
		}

		public Cpp.IType ToCpp(X11.IType type)
		{
			IDataTypeTranslation<X11.IType, Cpp.IType> translation;

			if (mDataTypeTranslations.TryGetValue(type, out translation))
			{
				if (translation == null)
					throw new NotSupportedException();

				return translation.CppType;
			}
			else if (mOverridenTypes.ContainsKey(type))
				return mOverridenTypes[type];
			else if (type is X11.EventType)
				return ToCpp((X11.EventType)type);
			else if (type is X11.RequestType)
				return ToCpp((X11.RequestType)type);
			else
				throw new NotSupportedException();
		}

		private Cpp.IType ToCpp(X11.EventType x11)
		{
			return mEventTypes[x11];
		}

		private Cpp.IType ToCpp(X11.RequestType x11)
		{
			return mRequestTypes[x11];
		}

		internal Cpp.Identifier GetCppId(X11.IType x11)
		{
			Identifier overridenId;

			if (mOverridenTypeIds.TryGetValue(x11, out overridenId))
				return overridenId;

			if (x11 is X11.Struct)
				return GetCppId((X11.Struct)x11);
			else if (x11 is X11.TypeAlias)
				return GetCppId((X11.TypeAlias)x11);
			else if (x11 is X11.Union)
				return GetCppId((X11.Union)x11);
			else if (x11 is X11.XidType)
				return GetCppId((X11.XidType)x11);
			else if (x11 is X11.Enum)
				return GetCppId((X11.Enum)x11);
			else if (x11 is X11.RequestType)
				return GetCppId((X11.RequestType)x11);
			else if (x11 is X11.EventType)
				return GetCppId((X11.EventType)x11);
			else
				throw new NotImplementedException();
		}

		private Cpp.Identifier GetCppId(X11.Struct x11)
		{
			return FirstUpperRestLower(x11.Name);
		}

		private Cpp.Identifier GetCppId(X11.TypeAlias x11)
		{
			return FirstUpperRestLower(x11.Name);
		}

		private Cpp.Identifier GetCppId(X11.Union x11)
		{
			return x11.Name;
		}

		private Cpp.Identifier GetCppId(X11.XidType x11)
		{
			return FirstUpperRestLower(x11.Name);
		}

		private Cpp.Identifier GetCppId(X11.Enum x11)
		{
			return x11.Name;
		}

		private Cpp.Identifier GetCppId(X11.RequestType x11)
		{
			return x11.Name;
		}

		private Cpp.Identifier GetCppId(X11.EventType x11)
		{
			return x11.Name;
		}

		internal Cpp.Identifier GetCppPublicFieldId(string name)
		{
			return name.Split('_').Select((x) => FirstUpperRestLower(x)).Aggregate((x, y) => x + y);
		}

		internal Cpp.Identifier GetCppPrivateFieldId(string name)
		{
			return "m" + GetCppPublicFieldId(name);
		}

		internal Cpp.Identifier GetCppLocalId(string name)
		{
			return Identifier.MakeValidIdentifier(name.Split('_').Select((x) => x.ToLowerInvariant()).Aggregate((x, y) => x + y));
		}
	}
}
