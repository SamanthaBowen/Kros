#ifndef Unicorn_Core_Symbolic_Blobs_TypeTaggedBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_TypeTaggedBlob_hpp

#include <memory>

#include "ExpressionBlob.hpp"
#include "RuntimeTypedBlob.hpp"
#include "SymbolBlob.hpp"

#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Blobs
{
	template <typename SymbolBlobT>
	class TypeTaggedBlob;

	namespace detail
	{
		template <typename TagBlobT, typename T>
		struct TypeTaggedBlobImpl
		{
			TagBlobT *TagBlob;

			TypeTaggedBlobImpl(TagBlobT *tagBlob) :
				TagBlob(tagBlob)
			{
			}

			T Read(char *&data)
			{
				auto tag = TagBlob->template Read<std::shared_ptr<Symbolic::Expressions::Expression>>(data);

				return
					Blobs::RuntimeTypedBlob<TypeTaggedBlob<TagBlobT>>
					(TagBlob, tag.get()).template Read<T>();
			}

			size_t GetWriteSize(const T &obj)
			{
				// TODO:
				/*
					auto tag = Express<T>();

					return
						TagBlob->GetWriteSize(tag) +
						RuntimeTypedBlob(tag.get()).GetWriteSize(obj);
				*/
			}

			template <typename Out>
			void Write(const T &obj, Out &out)
			{
				// TODO:
				/*
					auto tag = Express<T>();

					TagBlob->Write(tag, out);
					RuntimeTypedBlob(tag.get()).Write(obj, out);
				*/
			}
		};
	}

	template <typename SymbolBlobT>
	class TypeTaggedBlob
	{
		private:
			ExpressionBlob<SymbolBlobT> mTagBlob;
		public:
			TypeTaggedBlob(const std::shared_ptr<Core::Context> &context) :
				mTagBlob(context)
			{
			}

			TypeTaggedBlob(SymbolBlobT &&symbolBlob) :
				mTagBlob(std::move(symbolBlob))
			{
			}

			template <typename U>
			U Read(char *&data)
			{
				return detail::TypeTaggedBlobImpl<ExpressionBlob<SymbolBlob>, U>(&mTagBlob).Read(data);
			}

			template <typename Object>
			size_t GetWriteSize(const Object &obj)
			{
				return detail::TypeTaggedBlobImpl<ExpressionBlob<SymbolBlob>, Object>(&mTagBlob).GetWriteSize(obj);
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{
				detail::TypeTaggedBlobImpl<ExpressionBlob<SymbolBlob>, Object>(&mTagBlob).Write(obj, out);
			}
	};
}
}
}
}

#endif
