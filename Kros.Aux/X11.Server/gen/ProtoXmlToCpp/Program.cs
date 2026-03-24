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
using System.IO;
using System.Linq;
using System.Net;
using System.Text;
using System.Xml.Linq;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp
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

			var srcPath = Path.Combine(PathUp(Environment.CurrentDirectory, 4), "src", "Kros", "Aux", "X11");
			Console.WriteLine(srcPath);

			using (var response = protoXmlWr.GetResponse())
			{
				using (var responseStream = response.GetResponseStream())
				{
					Console.WriteLine("Loading xproto.xml.");

					var protoXml = XDocument.Load(responseStream);
					var protocol = new X11.Protocol(protoXml.Element(X11.Protocol.XmlName));
					var generator = new Generator(protocol);

					/*
					foreach
					(
						var type in protocol.Types
							.Where((x) => !(x is X11.Struct) && !(x is X11.TypeAlias) && !(x is X11.Enum) && !(x is X11.XidType))
							.Where((x) => true)
					)
						Console.WriteLine("// {0}", type.Name, type.GetType());
					*/

					/*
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
							Console.WriteLine("// {0}", ex.GetType().ToString());
						}

						Console.WriteLine();
					}*/

					//Console.WriteLine(generator.GenerateHpp(protocol.TypesByName["DEPTH"]));
					Console.WriteLine(generator.GenerateHpp(protocol.RequestTypesByMajorOpcode[17]));
					Console.WriteLine(generator.GenerateCpp(protocol.RequestTypesByMajorOpcode[17]));
					//Console.WriteLine(generator.GenerateCpp(protocol.EventTypesByResponseType[33]));

					//string hpp = generator.GenerateMajorOpcodeHpp();
					//string cpp = generator.GenerateMajorOpcodeCpp();
					//Console.WriteLine(hpp);
					//Console.WriteLine(cpp);

					//Console.Write("Generating files...");
					//GenerateResponseTypeHpp(srcPath, protocol);
					//GenerateResponseTypeCpp(srcPath, protocol);
					//File.WriteAllText(Path.Combine(directory, enumName + ".hpp"), code, new UTF8Encoding());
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
	}
}
