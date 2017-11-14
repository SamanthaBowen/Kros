#ifndef Unicorn_Core_Symbolic_Codecs_RemoteObjectCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_RemoteObjectCodec_hpp

#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/detail/RemoteObjectManager.hpp"
#include "Unicorn/Core/Symbolic/Codecs/RemoteReferenceCodec.hpp"

namespace Unicorn
{
namespace Core
{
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
		public:
			constexpr RemoteObjectCodec() = default;

			template <typename U, typename In>
			U Read(In &in) const
			{
				// Read from System to Local

				auto ref = RemoteReferenceCodec<EncodedOrder>().template Read<RemoteReference>(in);
				return detail::RemoteObjectConverter<U>()(Core::detail::RemoteObjectManager::GetInstance().Use(ref));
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
				// Write to System from Local

				throw std::logic_error("Not yet implemented.");

				auto ref = Core::detail::RemoteObjectManager::GetInstance().Host(obj);
				RemoteReferenceCodec<EncodedOrder>().Write(ref, out);
			}
	};
}
}
}
}

#endif
