#ifndef Kros_XrUi_detail_Parts_Cube_hpp
#define Kros_XrUi_detail_Parts_Cube_hpp

#include <boost/qvm/vec.hpp>

#include "Kros/XrUi/MovableEntity.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Meshes/MeshInstance.hpp"

namespace Kros::XrUi::detail::Parts
{
	class Cube :
		public MovableEntity
	{
		public:
			explicit Cube(bool hasFront = true);
			explicit Cube(Geometry::Size size, bool hasFront = true);
			explicit Cube(Geometry::Size size, const Scenes::Material &material);
			explicit Cube(bool hasFront, const Geometry::Size &size, const Scenes::Material &material);
			
			explicit Cube
			(
				Geometry::Length width, Geometry::Length height, Geometry::Length depth,
				bool hasFront = true
			);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			void SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth);
			void SetWidth(Geometry::Length width);
			void SetHeight(Geometry::Length height);
			void SetDepth(Geometry::Length depth);
			
			bool GetHasFront() const;
			void SetHasFront(bool hasFront);
			
			void SetMaterial(const Scenes::Material &material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			bool mHasFront;
			Geometry::Size mSize;
			Utils::poly_any<Scenes::Material> mMaterial;
			std::unique_ptr<Scenes::MeshInstance> mMeshInstance;
	};

	inline Cube::Cube(Geometry::Length width, Geometry::Length height, Geometry::Length depth, bool hasFront) :
		Cube({ width, height, depth }, hasFront)
	{
	}
	
	inline const Geometry::Size &Cube::GetSize() const
	{
		return mSize;
	}

	inline void Cube::SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth)
	{
		SetSize(boost::qvm::vec<Geometry::Length, 3>{width, height, depth});
	}
	
	inline void Cube::SetWidth(Geometry::Length width)
	{
		const auto size = GetSize();
		
		SetSize(width, Y(size), Z(size));
	}
	
	inline void Cube::SetHeight(Geometry::Length height)
	{
		const auto size = GetSize();
		
		SetSize(X(size), height, Z(size));
	}
	
	inline void Cube::SetDepth(Geometry::Length depth)
	{
		const auto size = GetSize();
		
		SetSize(X(size), Y(size), depth);
	}
}

#endif
