#include "Literal.hpp"

#include <memory>

#include <boost/core/demangle.hpp>
#include <boost/functional/hash.hpp>

#include <Unicorn/Utils/combined_hash.hpp>

#include "Unicorn/Core/RemoteReference.hpp"
#include "Unicorn/Core/Symbolic/Codecs/RemoteReferenceCodec.hpp"

using namespace std;

using boost::any;
using boost::core::demangle;
using boost::hash_combine;
using boost::hash_range;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic::Codecs;
using namespace Unicorn::Core::Symbolic::Expressions;

Literal::Literal(pair<FormatTag, std::vector<char>> &&data) :
	mFormatTag(data.first),
	mData(move(data.second))
{
}

bool Literal::equals(const Expression &other) const
{
	if (ExpressionType::Literal == other.GetType())
	{
		const Literal &otherLiteral = static_cast<const Literal &>(other);

		return
			(mFormatTag == otherLiteral.mFormatTag) &&
			(mData == otherLiteral.mData);
	}
	else
		return false;
}

bool Literal::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::Literal == otherType)
	{
		const Literal &otherLiteral = static_cast<const Literal &>(other);

		return
			(mFormatTag != otherLiteral.mFormatTag) ?
				(mFormatTag < otherLiteral.mFormatTag) : (mData < otherLiteral.mData);
	}
	else
		return ExpressionType::Literal < otherType;
}

size_t Literal::hash_code() const
{
	size_t hash = hash_range(mData.begin(), mData.end());
	hash_combine(hash, mFormatTag);

	return hash;
}

DEFINE_CLONE_OVERRIDES(Expression, Literal);

utf8 Literal::ToString() const
{
	switch (mFormatTag)
	{
		case Literal::FormatTag::Null:
			return "null";
		case Literal::FormatTag::Unit:
			return "unit.instance";
		case Literal::FormatTag::Bool:
			return GetValue<bool>() ? "true" : "false";
		case Literal::FormatTag::Int8:
			return std::to_string(GetValue<int8_t>());
		case Literal::FormatTag::Int16:
			return std::to_string(GetValue<int16_t>());
		case Literal::FormatTag::Int32:
			return std::to_string(GetValue<int32_t>());
		case Literal::FormatTag::Int64:
			return std::to_string(GetValue<int64_t>());
		case Literal::FormatTag::UInt7:
		case Literal::FormatTag::UInt8:
			return std::to_string(GetValue<uint8_t>());
		case Literal::FormatTag::UInt15:
		case Literal::FormatTag::UInt16:
			return std::to_string(GetValue<uint16_t>());
		case Literal::FormatTag::UInt31:
		case Literal::FormatTag::UInt32:
			return std::to_string(GetValue<uint32_t>());
		case Literal::FormatTag::UInt63:
		case Literal::FormatTag::UInt64:
			return std::to_string(GetValue<uint64_t>());
		case Literal::FormatTag::Float32:
			return std::to_string(GetValue<float>());
		case Literal::FormatTag::Float64:
			return std::to_string(GetValue<double>());
		case Literal::FormatTag::RemoteObject:
		{
			// TODO: return std::to_string(GetRemoteObject(ref))?

			auto d = mData.data();
			return RemoteReferenceCodec().Read<RemoteReference>(d).to_string();
		}
		case Literal::FormatTag::EncodingTaggedObject:
			return "Object of Type \"" + demangle(GetValue<any>().type().name());
	}
}

Expression::ExpressionType Literal::GetType() const
{
	return ExpressionType::Literal;
}

bool Literal::PatternMatches
(
	const Expression &expression,
	unordered_map<SymbolRef, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(expression);
}
