using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Net;
using System.Text;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp
{
	static class Program
	{
		static string PathUp(string path, int upCount)
		{
			for (int i = 0; i < upCount; ++i)
				path = Path.GetDirectoryName(path);

			return path;
		}

		public static void Main(string[] args)
		{
			XName xcbName = XName.Get("xcb");

			HashSet<XName> unknownElementNames = new HashSet<XName>();
			//WebRequest protoXmlWr = WebRequest.Create("https://cgit.freedesktop.org/xcb/proto/plain/src/xproto.xml");
			WebRequest protoXmlWr = WebRequest.Create("file:///home/sam/Downloads/xproto.xml");

			var srcPath = Path.Combine(PathUp(Environment.CurrentDirectory, 4), "src", "Unicorn", "Aux", "X11");
			Console.WriteLine(srcPath);

			using (var response = protoXmlWr.GetResponse())
			{
				using (var responseStream = response.GetResponseStream())
				{
					Console.WriteLine("Loading xproto.xml.");

					var protoXml = XDocument.Load(responseStream);
					var protocol = new X11.Protocol(protoXml.Element(X11.Protocol.XmlName));
					var generator = new Generator(protocol);

					//foreach (var type in protocol.Types)
					//	Console.WriteLine("{1} {0}", type.Name, type.GetType());

					foreach (var type in protocol.RequestTypes)
					{
						Console.WriteLine("// {1} {0}", type.Name, type.MajorOpcode);

						try
						{
							string hpp = generator.GenerateHpp(type);
							Console.WriteLine(hpp);


						}
						catch (Exception ex)
						{
							Console.WriteLine("// {2}", ex.GetType().ToString());
						}

						Console.WriteLine();
					}

					//Console.WriteLine(generator.GenerateHpp(protocol.TypesByName["FORMAT"] as X11.Struct));
					//Console.WriteLine(generator.GenerateHpp(protocol.RequestTypesByMajorOpcode[99]));

					//Console.Write("Generating files...");
					//GenerateResponseTypeHpp(srcPath, protocol);
					//GenerateResponseTypeCpp(srcPath, protocol);
					//Console.WriteLine(" done!");

					foreach (var element in protoXml.Elements())
					{
						if (element.Name != X11.Protocol.XmlName)
							unknownElementNames.Add(element.Name);
					}
				}
			}

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown Element Name: " + unknownElementName.ToString());
		}

		private static void GenerateMajorOpcodesHpp(string directory, X11.Protocol protocol)
		{
			GenerateEnumHpp(directory, "MajorOpcode", protocol.RequestTypes.ToDictionary((x) => x.Name, (x) => x.MajorOpcode));
		}

		private static void GenerateMajorOpcodesCpp(string directory, X11.Protocol protocol)
		{
			GenerateEnumCpp(directory, "MajorOpcode", protocol.RequestTypes.ToDictionary((x) => x.Name, (x) => x.MajorOpcode));
		}

		private static void GenerateErrorCodesHpp(string directory, X11.Protocol protocol)
		{
			GenerateEnumHpp(directory, "ErrorCode", protocol.ErrorTypes.ToDictionary((x) => x.Name, (x) => x.ErrorCode));
		}

		private static void GenerateErrorCodesCpp(string directory, X11.Protocol protocol)
		{
			GenerateEnumCpp(directory, "ErrorCode", protocol.ErrorTypes.ToDictionary((x) => x.Name, (x) => x.ErrorCode));
		}

		private static void GenerateResponseTypeHpp(string directory, X11.Protocol protocol)
		{
			KeyValuePair<string, byte>[] builtins =
				new KeyValuePair<string, byte>[2]
				{
					new KeyValuePair<string, byte>("Error", 0),
					new KeyValuePair<string, byte>("Reply", 1)
				};

			var events = protocol.EventTypes.ToDictionary((x) => x.Name, (x) => x.ResponseType);

			GenerateEnumHpp(directory, "ResponseType", builtins.Union(events));
		}

		private static void GenerateResponseTypeCpp(string directory, X11.Protocol protocol)
		{
			KeyValuePair<string, byte>[] builtins =
				new KeyValuePair<string, byte>[2]
				{
					new KeyValuePair<string, byte>("Error", 0),
					new KeyValuePair<string, byte>("Reply", 1)
				};

			var events = protocol.EventTypes.ToDictionary((x) => x.Name, (x) => x.ResponseType);

			GenerateEnumCpp(directory, "ResponseType", builtins.Union(events));
		}

		private static void GenerateEnumHpp(string directory, string enumName, IEnumerable<KeyValuePair<string, byte>> values)
		{
			string code = new Generator(null).GenerateEnumHpp(enumName, values);

			File.WriteAllText(Path.Combine(directory, enumName + ".hpp"), code, new UTF8Encoding());
		}

		private static void GenerateEnumCpp(string directory, string enumName, IEnumerable<KeyValuePair<string, byte>> values)
		{
			string code = new Generator(null).GenerateEnumCpp(enumName, values);

			File.WriteAllText(Path.Combine(directory, enumName + ".cpp"), code, new UTF8Encoding());
		}
	}
}
