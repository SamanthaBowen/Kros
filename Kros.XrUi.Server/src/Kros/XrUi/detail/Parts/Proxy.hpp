#ifndef Kros_XrUi_detail_Parts_Proxy_hpp
#define Kros_XrUi_detail_Parts_Proxy_hpp

#include <boost/qvm/vec.hpp>

#include "Kros/XrUi/MovableEntity.hpp"

namespace Ogre
{
	class Material;
	class Mesh;
}

namespace Kros::XrUi::detail
{
	class Theme;

	namespace Parts
	{
		class Proxy :
			public MovableEntity
		{
			friend class detail::Theme;

			public:
				Proxy();
				explicit Proxy(const boost::qvm::vec<double, 3> &scale);

				const boost::qvm::vec<double, 3> &GetScale() const;
				void SetScale(const boost::qvm::vec<double, 3> &scale);
				void SetScale(double scaleX, double scaleY, double scaleZ);
				void SetMesh(const std::shared_ptr<Ogre::Mesh> &mesh);
				void SetMaterial(const std::shared_ptr<Ogre::Material> &material);
			protected:
				virtual void HandleThemeChanged() override;
			private:
				boost::qvm::vec<double, 3> mScale;
				std::shared_ptr<Ogre::Mesh> mMesh;
				std::shared_ptr<Ogre::Material> mMaterial;

				Ogre::SceneNode *mOgreInner;
				Ogre::Entity *mOgreEntity;

				boost::signals2::scoped_connection mIsPresentedEffectiveChangedConnection;

				void InitializeOgre();

				Utils::locked_ptr<Ogre::SceneNode> GetOgreInnerSceneNode();
				Utils::locked_ptr<Ogre::Entity> GetOgreEntity();

				void HandleEffectiveIsPresentedChanged(bool oldIsPresented, bool newIsPresented);
		};

		inline const boost::qvm::vec<double, 3> &Proxy::GetScale() const
		{
			return mScale;
		}

		inline void Proxy::SetScale(double scaleX, double scaleY, double scaleZ)
		{
			SetScale(boost::qvm::vec<double, 3>{scaleX, scaleY, scaleZ});
		}
	}
}

#endif
