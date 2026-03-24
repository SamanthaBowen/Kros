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

#include "Kros/Utils/cloneable.hpp"
#include "Kros/Utils/equatable.hpp"
#include "Kros/Utils/Poly/poly_any.hpp"
#include "Kros/Utils/Macros/CloneableMacros.hpp"
#include "Kros/Utils/Macros/HashableMacros.hpp"

using namespace std;
using namespace Kros::Utils;

namespace
{
	class Base :
		public equatable<Base>, public cloneable<Base>
	{
		public:
			virtual size_t hash_code() const override
			{
				return std::hash<string>()(to_string());
			}

			virtual string to_string() const = 0;
	};

	class A :
		public Base
	{
		public:
			const int Value;

			A() : A(0) {}
			A(int value) : Value(value) {}

			virtual bool equals(const Base &other) const override
			{
				const A *otherA = dynamic_cast<const A *>(&other);

				if (otherA)
					return Value == otherA->Value;
				else
					return false;
			}

			virtual size_t hash_code() const override
			{
				return Value;
			}

			virtual string to_string() const override { return "A " + std::to_string(Value); }

			DECLARE_AND_DEFINE_CLONE_OVERRIDES(Base, A);
	};

	class B :
		public Base
	{
		public:
			virtual bool equals(const Base &other) const override
			{
				return dynamic_cast<const B *>(&other);
			}

			virtual string to_string() const override { return "B"; }

			DECLARE_AND_DEFINE_CLONE_OVERRIDES(Base, B);
	};
}

DECLARE_AND_DEFINE_STD_HASH(Base);

bool TestClone()
{
	cout << "### Testing Clone ###" << endl;

	cout << "- Clone -" << endl;
	{
		A a = A(1);
		Base *ar = a.clone();
		cout << "TODO: Assert " << &a << " != " << ar << endl;
		cout << "TODO: Assert " << a.to_string() << " == " << ar->to_string() << endl;
		delete ar;
	}

	cout << "- Move Clone -" << endl;
	{
		A a = A(2);
		Base *ar = std::move(a).clone();
		cout << "TODO: Assert " << &a << " != " << ar << endl;
		cout << "TODO: Assert A 2 == " << ar->to_string() << endl;
		delete ar;
	}

	cout << "- Clone Shared -" << endl;
	{
		A a = A(3);
		shared_ptr<Base> as = a.clone_shared();
		cout << "TODO: Assert " << &a << " != " << as.get() << endl;
		cout << "TODO: Assert " << a.to_string() << " == " << as->to_string() << endl;
	}

	cout << "- Move Clone Shared -" << endl;
	{
		A a = A(4);
		shared_ptr<Base> as = std::move(a).clone_shared();
		cout << "TODO: Assert " << &a << " != " << as.get() << endl;
		cout << "TODO: Assert A 4 == " << as->to_string() << endl;
	}

	cout << "- Clone Unique -" << endl;
	{
		A a = A(5);
		unique_ptr<Base> au = a.clone_unique();
		cout << "TODO: Assert " << &a << " != " << au.get() << endl;
		cout << "TODO: Assert " << a.to_string() << " == " << au->to_string() << endl;
	}

	cout << "- Move Clone Unique -" << endl;
	{
		A a = A(6);
		unique_ptr<Base> au = std::move(a).clone_unique();
		cout << "TODO: Assert " << &a << " != " << au.get() << endl;
		cout << "TODO: Assert A 6 == " << au->to_string() << endl;
	}

	// TODO: Return result.
	cout << endl;
	return true;
}

bool TestPolyAny()
{
	cout << "### Testing Poly Any ###" << endl;

	cout << "- Copy and Move Value Construct -" << endl;
	poly_any<A> cm0 = A(1001);
	poly_any<Base> cm1 = (const A &)cm0;
	cout << "TODO: Assert A 1001 == " << ((Base &)(cm0)).to_string() << endl;
	cout << "TODO: Assert A 1001 == " << ((Base &)(cm1)).to_string() << endl;

	cout << "- Construct from Unique Ptr -" << endl;
	poly_any<Base> itemA(make_unique<A>());

	cout << "- Move Construct -" << endl;
	poly_any<Base> itemB(poly_any<B>(make_unique<B>()));

	cout << "- Readonly Access -" << endl;
	cout << "TODO: Assert A == " << ((const Base &)((const poly_any<Base> &)(itemA))).to_string() << endl;
	cout << "TODO: Assert B == " << ((const Base &)((const poly_any<Base> &)(itemB))).to_string() << endl;

	cout << "- Regular Access -" << endl;
	cout << "TODO: Assert A == " << ((Base &)(itemA)).to_string() << endl;
	cout << "TODO: Assert B == " << ((Base &)(itemB)).to_string() << endl;

	cout << "- Compare -" << endl;
	cout << "TODO: Assert " << (poly_any<A>(A(42)) == A(42)) << endl;
	cout << "TODO: Assert " << (poly_any<A>(A(42)) == poly_any<A>(A(42))) << endl;
	cout << "TODO: Assert " << (poly_any<Base>(A(42)) == poly_any<Base>(A(42))) << endl;
	cout << "TODO: Assert " << (poly_any<Base>(A(42)) == A(42)) << endl;
	cout << "TODO: Assert " << (poly_any<A>(A(42)) != poly_any<A>(A(47))) << endl;
	cout << "TODO: Assert " << (poly_any<A>(A(42)) != A(47)) << endl;
	cout << "TODO: Assert " << (poly_any<Base>(A(42)) != poly_any<Base>(B())) << endl;
	cout << "TODO: Assert " << (poly_any<Base>(A(42)) != B()) << endl;

	cout << "- Swaps -" << endl;
	//void swap(poly_any<T> &other)
	swap(itemA, itemB);
	itemA.swap(itemB);
	swap(itemA, itemB);
	cout << "TODO: Assert B == " << ((Base &)(itemA)).to_string() << endl;
	cout << "TODO: Assert A == " << ((Base &)(itemB)).to_string() << endl;
	swap(itemA, itemB);

	cout << "- Hashes -" << endl;
	cout << "TODO: Assert " << std::hash<Base>()(A()) << " == " << std::hash<poly_any<Base>>()(itemA) << endl;
	cout << "TODO: Assert " << std::hash<Base>()(B()) << " == " << std::hash<poly_any<Base>>()(itemB) << endl;

	// TODO: Use proper unit test stuff.
	cout << endl;
	return true;
}
