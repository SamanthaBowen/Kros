using System;
using System.Collections.Generic;
using System.Net;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp
{
	static class Program
	{
		public static void Main(string[] args)
		{
			XName xcbName = XName.Get("xcb");

			HashSet<XName> unknownElementNames = new HashSet<XName>();
			//WebRequest protoXmlWr = WebRequest.Create("https://cgit.freedesktop.org/xcb/proto/plain/src/xproto.xml");
			WebRequest protoXmlWr = WebRequest.Create("file:///home/sam/Downloads/xproto.xml");

			using (var response = protoXmlWr.GetResponse())
			{
				using (var responseStream = response.GetResponseStream())
				{
					Console.WriteLine("Loading xproto.xml.");

					var protoXml = XDocument.Load(responseStream);

					foreach (var element in protoXml.Elements())
					{
						if (element.Name == Protocols.Protocol.XmlName)
						{
							var protocol = new Protocols.Protocol(element);

							GenerateMajopOpcodeHpp(protocol);
						}
						else
							unknownElementNames.Add(element.Name);
					}
				}
			}

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown Element Name: " + unknownElementName.ToString());
		}

		private static void GenerateMajopOpcodeHpp(Protocols.Protocol protocol)
		{
			Cpp.NamespaceDefinition unicornDef = new Cpp.NamespaceDefinition("Unicorn");
			Cpp.NamespaceDefinition unicornAuxX11Def = unicornDef.DefineNamespace("Aux").DefineNamespace("X11");

			Cpp.EnumClassDefinition majorOpcodeDef = unicornAuxX11Def.DefineEnumClass("MajorOpcode", "uint8_t");
			Cpp.QualifiedType majorOpcodeType = new Cpp.QualifiedType("MajorOpcode");
			foreach (var requestType in protocol.RequestTypes)
				majorOpcodeDef.AddValue(requestType.Name, requestType.MajorOpcode);

			Cpp.FunctionDeclaration toStringDec = unicornAuxX11Def.DeclareFunction("to_string");
			Cpp.QualifiedType stdType = new Cpp.QualifiedType("std");
			toStringDec.ReturnType = new Cpp.QualifiedType(stdType, "string");
			toStringDec.AddParameter("majorOpcode", majorOpcodeType);

			Console.WriteLine(unicornDef.ToString());
		}
	}
}
