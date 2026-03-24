/*
	Kros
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

#include "TestSession.hpp"

#include <iostream>
#include <queue>

#include "Kros/Core/Tasks/Intents.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Intents;

TestSession::TestSession(ActivateSessionIntent intent) :
	// HACK: Just to get this working since Opaque is a virtual base.
	Opaque(Session::symbolic_type()),
	Session(move(intent))
{
	const auto& intentClasses = Intents::GetClasses();

	mIntentClassesByCommands.emplace("open", intentClasses.Open);
	mIntentClassesByCommands.emplace("view", intentClasses.View);
	mIntentClassesByCommands.emplace("edit", intentClasses.Edit);
	mIntentClassesByCommands.emplace("play", intentClasses.Play);
}

namespace
{
	string_view TokenizeQuoted(string_view& str, string_view closingQuote)
	{
		for (size_t index = 0; index < str.length(); ++index)
		{
			if (string_view(str).substr(index).starts_with(closingQuote))
			{
				auto token = str.substr(0, index);
				str = str.substr(index + closingQuote.length());
				return token;
			}
		}

		auto token = str;
		str = str.substr(0, str.length());
		return token;
	}

	queue<string_view> Tokenize(string_view str)
	{
		queue<string_view> tokens;

		string_view token = str;

		while (0 < str.length())
		{
			optional<string_view> closingQuote;

			if (str.starts_with("\""))
				closingQuote = "\"";
			else if (str.starts_with("'"))
				closingQuote = "'";
			else if (str.starts_with("“"))
				closingQuote = "”";
			else if (str.starts_with("‘"))
				closingQuote = "’";

			if (closingQuote)
			{
				if (!token.empty())
				{
					token = token.substr(0, token.length() - str.length());
					tokens.push(token);
				}

				TokenizeQuoted(str, *closingQuote);
				token = str;
			}
			else if (str.starts_with(' '))
			{
				if (!token.empty())
				{
					token = token.substr(0, token.length() - str.length());
					tokens.push(token);
				}

				str = str.substr(1);
				token = str;
			}
			else if (str.starts_with('='))
			{
				if (!token.empty())
				{
					token = token.substr(0, token.length() - str.length());
					tokens.push(token);
				}

				token = str;
				str = str.substr(1);
				token = token.substr(0, token.length() - str.length());
				tokens.push(token);
				token = str;
			}
			else
				str = str.substr(1);
		}

		if (!token.empty())
		{
			token = token.substr(0, token.length() - str.length());
			tokens.push(token);
		}

		return tokens;
	}
}

void TestSession::RunCli()
{
	string prompt = "$ ";

	cout << "Kros Test CLI Session" << endl;

	while (true)
	{
		cout << prompt << flush;

		string line;
		getline(cin, line);

		// Tokenize
		queue<string_view> tokens = Tokenize(line);

		// Command
		string_view command;
		if (tokens.empty())
			command = "";
		else
		{
			command = tokens.front();
			tokens.pop();
		}

		if (command == "")
			;
		else if (command == "exit")
			break;
		else if (command == "tokens")
		{
			while (!tokens.empty())
			{
				auto token = tokens.front();
				tokens.pop();

				cout << token << endl;
			}
		}
		else if (command == "help")
		{
			cout << "exit" << endl;
			cout << "help" << endl;
			cout << "tokens" << endl;
		}
		else
		{
			auto intentClassIter = mIntentClassesByCommands.find(string(command));

			if (intentClassIter != mIntentClassesByCommands.end())
			{
				const auto& intentClass = intentClassIter->second;

				if (intentClass.SubtypeOf(Intents::GetClasses().Activity))
				{
					const auto& activityIntentClass = ActivityIntentClass(intentClass);

					// Resource
					string_view resource;
					if (tokens.empty())
						cout << command << ": Missing resource argument." << endl;
					else
					{
						resource = tokens.front();
						tokens.pop();

						Launch(ActivityIntent(activityIntentClass, uri(resource), {}));
					}
				}
				else
					cout << command << ": Non-Activity intents not yet supported." << endl;
			}
			else
				cout << command << ": Command not recognized." << endl;
		}
	}
}
