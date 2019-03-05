#ifndef Unicorn_Aux_Media_FormatChange_hpp
#define Unicorn_Aux_Media_FormatChange_hpp

#include <typeindex>
#include <typeinfo>
#include <Unicorn/Utils/Poly/poly_flyweight.hpp>

#include "Message.hpp"
#include "StreamFormat.hpp"

namespace Unicorn::Aux::Media
{
	class FormatChange :
		public Message
	{
		public:
			class Format :
				public detail::MessageFormat_<FormatChange>
			{
				public:
					Format();

					virtual bool equals(const MessageFormat &other) const override;
					virtual size_t hash_code() const override;
					virtual MessageFormat *clone() const& override;
			};

			static constexpr const Element Element = Element::Control;

			FormatChange(const FormatChange &other);
			FormatChange(FormatChange &&other);
			FormatChange(const Utils::poly_flyweight<Format> &format);

			FormatChange &operator =(const FormatChange &rhs);
			FormatChange &operator =(FormatChange &&rhs);

			//Utils::poly_flyweight<Format> GetFormat() const;

			Utils::poly_flyweight<StreamFormat> GetStreamFormat() const;
			void SetStreamFormat(const Utils::poly_flyweight<StreamFormat> &streamFormat);
		private:
			Utils::poly_flyweight<StreamFormat> mStreamFormat;

			virtual Utils::poly_flyweight<MessageFormat> GetFormatImpl() const override final;
			virtual void AssignUnchecked(const Message &rhs) override;
			virtual void AssignUnchecked(Message &&rhs) override;
	};

	inline FormatChange::Format::Format()
	{
	}

	inline bool FormatChange::Format::equals(const MessageFormat &other) const
	{
		return dynamic_cast<const FormatChange::Format *>(&other);
	}

	inline size_t FormatChange::Format::hash_code() const
	{
		return std::type_index(typeid(FormatChange)).hash_code();
	}

	inline MessageFormat *FormatChange::Format::clone() const&
	{
		return new FormatChange::Format();
	}

	inline FormatChange &FormatChange::operator =(const FormatChange &rhs)
	{
		mStreamFormat = rhs.mStreamFormat;
		Message::operator =((Message &)rhs);
		return *this;
	}

	inline FormatChange &FormatChange::operator =(FormatChange &&rhs)
	{
		mStreamFormat = std::move(rhs.mStreamFormat);
		Message::operator =((Message &)rhs);
		return *this;
	}

	inline void FormatChange::AssignUnchecked(const Message &rhs)
	{
		*this = static_cast<const FormatChange &>(rhs);
	}

	inline void FormatChange::AssignUnchecked(Message &&rhs)
	{
		*this = std::move(static_cast<FormatChange &>(rhs));
	}

	/*
	inline Utils::poly_flyweight<FormatChange::Format> FormatChange::GetFormat() const
	{
		return FormatChange::Format();
	}
	*/

	inline Utils::poly_flyweight<MessageFormat> FormatChange::GetFormatImpl() const
	{
		return FormatChange::Format();
	}

	inline Utils::poly_flyweight<StreamFormat> FormatChange::GetStreamFormat() const
	{
		return mStreamFormat;
	}

	inline void FormatChange::SetStreamFormat(const Utils::poly_flyweight<StreamFormat> &streamFormat)
	{
		mStreamFormat = streamFormat;
	}
}

#endif
