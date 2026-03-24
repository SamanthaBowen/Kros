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

#ifndef Kros_XrUi_Scenes_HandlePool_hpp
#define Kros_XrUi_Scenes_HandlePool_hpp

#include <Kros/Utils/Memory/object_pool.hpp>

namespace Kros::XrUi::Scenes
{
	template <typename Handle, size_t Capacity = Utils::dynamic_capacity>
	class HandlePool
	{
		public:
			template <typename Factory>
			HandlePool(Factory&& factory);

			Handle TryAllocate();
			Handle Allocate();
		private:
			using Impl = std::remove_pointer_t<decltype(std::declval<Handle>().GetImpl().get())>;

			/*
				HACK: It would be more efficient to internally allocate
				the implementations rather than the Handles, but that's hard.
			*/
			Utils::object_pool<Handle, Capacity> mPool;
	};

	template <typename Handle, size_t Capacity>
	template <typename Factory>
	inline HandlePool<Handle, Capacity>::HandlePool(Factory&& factory) :
		mPool([factory { std::forward<Factory>(factory) }] () { return new Handle(factory()); })
	{
	}

	template <typename Handle, size_t Capacity>
	Handle HandlePool<Handle, Capacity>::TryAllocate()
	{
		auto handlePtrShared = mPool.try_allocate();
		auto handlePtrRaw = handlePtrShared.get();

		return Handle(std::shared_ptr<Impl>(move(handlePtrShared), handlePtrRaw ? handlePtrRaw->GetImpl() : nullptr));
	}

	template <typename Handle, size_t Capacity>
	Handle HandlePool<Handle, Capacity>::Allocate()
	{
		auto handlePtrShared = mPool.allocate();
		auto handlePtrRaw = handlePtrShared.get();

		return
			Handle
			(
				std::shared_ptr<Impl>
				(
					std::shared_ptr<Handle>(move(handlePtrShared)),
					handlePtrRaw->GetImpl().get()
				)
			);
	}
}

#endif
