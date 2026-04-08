#ifndef __C_RENDER_PIPELINE_H_INCLUDED__
#define __C_RENDER_PIPELINE_H_INCLUDED__

#include "IRenderPipeline.h"
#include "ISceneNode.h"
#include "CAttributes.h"
#include "SceneParameters.h"
#include "ILightManager.h"

#include "irrArray.h"
#include "irrString.h"
#include "path.h"
#include "vector3d.h"
#include "dimension2d.h"
#include "SColor.h"
#include "ETerrainElements.h"
#include "ESceneNodeTypes.h"
#include "ESceneNodeAnimatorTypes.h"
#include "EMeshWriterEnums.h"
#include "IGeometryCreator.h"
#include "ISkinnedMesh.h"
#include "IVideoDriver.h"

#include "IFileSystem.h"
#include "SAnimatedMesh.h"
#include "CMeshCache.h"
#include "IXMLWriter.h"
#include "ISceneUserDataSerializer.h"
#include "IGUIEnvironment.h"
#include "IMaterialRenderer.h"
#include "IReadFile.h"
#include "IWriteFile.h"
#include "ISceneLoader.h"

namespace irr
{
	namespace video
	{
		class IVideoDriver;
	}
	namespace scene
	{
		class ICameraSceneNode;

		class CRenderPipeline : public IRenderPipeline, public ISceneNode
		{
		public:
			CRenderPipeline(video::IVideoDriver* driver);
			virtual ~CRenderPipeline();
			void processPipelineScene();
			void drawOffScreenQuad();
			void drawCurrentObject();
			virtual ICameraSceneNode* getActiveCamera() const;
			virtual core::array<ISceneNode*> getLightList() const;
		private:			
			inline void resetDebugAttributes();
			inline void setTransforms();
			inline void updateCamera();
			inline void renderCamera();
			inline void renderLights();
			inline void renderSkyBoxes();
			inline void renderDefaultNodes();
			inline void renderShadowNodes();
			inline void renderTransparentNodes();
			inline void renderTransparentEffectNodes();
			inline void unregisterSceneNodes();
		protected:
			void processPipeline();
			struct DefaultNodeEntry
			{
				DefaultNodeEntry(ISceneNode* n) :
					Node(n), TextureValue(0)
				{
					if (n->getMaterialCount())
						TextureValue = (n->getMaterial(0).getTexture(0));
				}

				bool operator < (const DefaultNodeEntry& other) const
				{
					return (TextureValue < other.TextureValue);
				}

				ISceneNode* Node;
			private:
				void* TextureValue;
			};

			//! sort on distance (center) to camera
			struct TransparentNodeEntry
			{
				TransparentNodeEntry(ISceneNode* n, const core::vector3df& camera)
					: Node(n)
				{
					Distance = Node->getAbsoluteTransformation().getTranslation().getDistanceFromSQ(camera);
				}

				bool operator < (const TransparentNodeEntry& other) const
				{
					return Distance >= other.Distance;
				}

				ISceneNode* Node;
			private:
				f64 Distance;
			};

			//! sort on distance (sphere) to camera
			struct DistanceNodeEntry
			{
				DistanceNodeEntry(ISceneNode* n, const core::vector3df& cameraPos)
					: Node(n)
				{
					setNodeAndDistanceFromPosition(n, cameraPos);
				}

				bool operator < (const DistanceNodeEntry& other) const
				{
					return Distance < other.Distance;
				}

				void setNodeAndDistanceFromPosition(ISceneNode* n, const core::vector3df& fromPosition)
				{
					Node = n;
					Distance = Node->getAbsoluteTransformation().getTranslation().getDistanceFromSQ(fromPosition);
					Distance -= Node->getBoundingBox().getExtent().getLengthSQ() * 0.5;
				}

				ISceneNode* Node;
			private:
				f64 Distance;
			};

			//! Pointer to the video driver
			video::IVideoDriver* Driver;

			core::array<ISceneNode*> CameraList;
			core::array<ISceneNode*> LightList;
			core::array<ISceneNode*> ShadowNodeList;
			core::array<ISceneNode*> SkyBoxList;
			core::array<DefaultNodeEntry> SolidNodeList;
			core::array<TransparentNodeEntry> TransparentNodeList;
			core::array<TransparentNodeEntry> TransparentEffectNodeList;

			//! current active camera
			ICameraSceneNode* ActiveCamera;
			core::vector3df camWorldPos; // Position of camera for transparent nodes.

			video::SColor ShadowColor;
			video::SColorf AmbientLight;

			//! String parameters
			// NODE: Attributes are slow and should only be used for debug-info and not in release
			io::CAttributes Parameters;

			E_SCENE_NODE_RENDER_PASS CurrentRendertime;

			//! An optional callbacks manager to allow the user app finer control
			//! over the scene lighting and rendering.
			ILightManager* LightManager;
		};

	} // end namespace scene
} // end namespace irr
#endif // __C_RENDER_PIPELINE_H_INCLUDED__
