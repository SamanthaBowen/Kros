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

#include <iostream>

#include "Kros/Utils/ObservableContainers/observable_vector.hpp"
#include "Kros/Utils/ObservableContainers/observable_list.hpp"
#include "Kros/Utils/ObservableContainers/observable_unordered_set.hpp"
#include "Kros/Utils/ObservableContainers/observable_set.hpp"

#include "TestObservableContainers.hpp"

using namespace std;
using namespace Kros::Utils::ObservableContainers;

namespace
{
	template <typename Collection>
	void ConnectChangedSequence(Collection &&collection)
	{
		collection.connect_changed
		(
			[](size_t index, auto &&removedItems, auto &&addedItems, auto &&invalidatedIterator)
			{
				cout << "At " << index << ", removed (";

				bool firstR = true;
				for (auto &&item : removedItems)
				{
					if (firstR)
						firstR = false;
					else
						cout << ", ";
					cout << item;
				}

				cout << ") and added (";

				bool firstA = true;
				for (auto &&item : addedItems)
				{
					if (firstA)
						firstA = false;
					else
						cout << ", ";
					cout << item;
				}

				cout << ")." << endl;
			}
		);
	}

	template <typename Collection>
	void ConnectChangedAssociative(Collection &&collection)
	{
		collection.connect_changed
		(
			[](auto &&removedItems, auto &&addedItems, auto &&invalidatedIterator)
			{
				cout << "Removed (";

				bool firstR = true;
				for (auto &&item : removedItems)
				{
					if (firstR)
						firstR = false;
					else
						cout << ", ";
					cout << item;
				}

				cout << ") and added (";

				bool firstA = true;
				for (auto &&item : addedItems)
				{
					if (firstA)
						firstA = false;
					else
						cout << ", ";
					cout << item;
				}

				cout << ")." << endl;
			}
		);
	}
}

bool TestObservableContainers()
{
	observable_vector<int> intsV;
	observable_list<int> intsL;
	observable_unordered_set<int> intsUS;
	observable_set<int> intsS;

	ConnectChangedSequence(intsV);
	ConnectChangedSequence(intsL);
	ConnectChangedAssociative(intsUS);
	ConnectChangedAssociative(intsS);

	cout << "Vector" << endl;
	intsV.clear();
	intsV.push_back(0);
	intsV.push_back(3);
	auto itrV = intsV.begin();
	std::advance(itrV, 1);
	itrV = intsV.insert(itrV, 2);
	intsV.emplace(itrV, 1);
	intsV.erase(intsV.begin());
	intsV.erase(intsV.begin());
	intsV.clear();
	cout << endl;

	cout << "List" << endl;
	intsL.clear();
	intsL.push_back(0);
	intsL.push_back(3);
	auto itrL = intsL.begin();
	std::advance(itrL, 1);
	itrL = intsL.insert(itrL, 2);
	intsL.emplace(itrL, 1);
	intsL.erase(intsL.begin());
	intsL.erase(intsL.begin());
	intsL.clear();
	cout << endl;

	cout << "Unordered Set" << endl;
	intsUS.clear();
	intsUS.insert({52, 42});
	intsUS.emplace(1);
	intsUS.erase(52);
	intsUS.erase(intsUS.find(1));
	intsUS.clear();
	cout << endl;

	cout << "Set" << endl;
	intsS.clear();
	intsS.insert({52, 42});
	intsS.emplace(1);
	intsS.erase(52);
	intsS.erase(intsS.find(1));
	intsS.clear();
	cout << endl;

	return true;
}
