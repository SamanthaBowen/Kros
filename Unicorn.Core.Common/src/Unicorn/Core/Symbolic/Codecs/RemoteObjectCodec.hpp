#ifndef Unicorn_Core_Symbolic_Codecs_RemoteObjectCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_RemoteObjectCodec_hpp

#include "RemoteReferenceCodec.hpp"

namespace Unicorn
{
namespace Core
{
	class RemoteObject;

	namespace Symbolic
	{
	namespace Codecs
	{
		namespace detail
		{
			template <typename T>
			struct RemoteObjectConverter
			{
				T operator()(std::shared_ptr<RemoteObject> &&obj) const
				{
					return T(std::move(obj));
				}
			};

			template <typename Te>
			struct RemoteObjectConverter<std::shared_ptr<Te>>
			{
				std::shared_ptr<Te> operator()(std::shared_ptr<RemoteObject> &&obj) const
				{
					return std::static_pointer_cast<Te>(std::move(obj));
				}
			};
		}

		template <boost::endian::order EncodedOrder = boost::endian::order::native>
		class RemoteObjectCodec
		{
			private:
				std::shared_ptr<RemoteObject> ReadObject(RemoteReference ref) const;
				RemoteReference WriteObject(const std::shared_ptr<RemoteObject> &obj) const;
			public:
				constexpr RemoteObjectCodec() = default;

				template <typename U, typename In>
				U Read(In &in) const
				{
					auto ref = RemoteReferenceCodec<EncodedOrder>().template Read<RemoteReference>(in);
					return detail::RemoteObjectConverter<U>()(ReadObject(ref));
				}

				static constexpr size_t GetWriteSize()
				{
					return RemoteReferenceCodec().GetWriteSize();
				}

				constexpr size_t GetWriteSize(const std::shared_ptr<RemoteObject> &obj) const
				{
					return GetWriteSize();
				}

				template <typename Out>
				void Write(const std::shared_ptr<RemoteObject> &obj, Out &out) const
				{
					auto ref = WriteObject(obj);
					RemoteReferenceCodec<EncodedOrder>().Write(ref, out);
				}
		};

		extern template class RemoteObjectCodec<boost::endian::order::big>;
		extern template class RemoteObjectCodec<boost::endian::order::little>;
	}
	}
}
}

#endif
