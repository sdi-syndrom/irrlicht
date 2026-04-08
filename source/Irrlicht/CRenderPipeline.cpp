#include "IrrCompileConfig.h"
#include "CRenderPipeline.h"
#include "ICameraSceneNode.h"
#include "ISceneNodeAnimatorCameraFPS.h"
#include "ISceneNodeAnimatorCameraMaya.h"
#include "ISceneNodeAnimatorCollisionResponse.h"
#include "os.h"

namespace irr
{
	namespace scene
	{
		CRenderPipeline::CRenderPipeline(video::IVideoDriver *driver)
			: ISceneNode(0, 0)
			, Driver(driver)
			, ActiveCamera(0)
			, ShadowColor(150, 0, 0, 0)
			, AmbientLight(0, 0, 0, 0)
			, CurrentRendertime(ESNRP_NONE)
			, LightManager(0)
		{}
		CRenderPipeline::~CRenderPipeline()
		{}

		void CRenderPipeline::processPipeline()
		{
			// do animations and other stuff.
			OnAnimate(os::Timer::getTime());
			OnRegisterSceneNode();

			if (Driver->hasSceneEffects())
			{
				Driver->renderPreEffectPass();
				Driver->renderStdEffectPass();
				Driver->renderPostEffectPass();
			}
			else
			{
				processPipelineScene();
			}
			unregisterSceneNodes();
		}

		void CRenderPipeline::processPipelineScene()
		{
#ifdef _IRR_SCENEMANAGER_DEBUG
			resetDebugAttributes();
#endif
			setTransforms();

			// TODO: This should not use an attribute here but a real parameter when necessary (too slow!)
			Driver->setAllowZWriteOnTransparent(Parameters.getAttributeAsBool(ALLOW_ZWRITE_ON_TRANSPARENT));

			updateCamera();

			if (LightManager)
				LightManager->OnPreRender(LightList);

			renderCamera();

			renderLights();

			renderSkyBoxes();

			renderDefaultNodes();

			renderShadowNodes();

			renderTransparentNodes();

			renderTransparentEffectNodes();

			if (LightManager)
				LightManager->OnPostRender();

			CurrentRendertime = ESNRP_NONE;
		}

		void CRenderPipeline::drawOffScreenQuad()
		{
			Driver->drawOffScreenQuad();
		}

		void CRenderPipeline::drawCurrentObject()
		{
			Driver->drawCurrentObject();
		}

		ICameraSceneNode* CRenderPipeline::getActiveCamera() const
		{
			return ActiveCamera;
		}

		core::array<ISceneNode*> CRenderPipeline::getLightList() const
		{
			return LightList;
		}

		//ALL FOLOWING FUNCTIONS ARE PRIVATE AND FROM THE REDERPIPELINE
		//! pre render stuff
		inline void CRenderPipeline::setTransforms()
		{
			// reset all transforms
			Driver->setMaterial(video::SMaterial());
			Driver->setTransform(video::ETS_PROJECTION, core::IdentityMatrix);
			Driver->setTransform(video::ETS_VIEW, core::IdentityMatrix);
			Driver->setTransform(video::ETS_WORLD, core::IdentityMatrix);
			for (u32 i = video::ETS_COUNT - 1; i >= video::ETS_TEXTURE_0; --i)
				Driver->setTransform((video::E_TRANSFORMATION_STATE)i, core::IdentityMatrix);
		}

		inline void CRenderPipeline::updateCamera()
		{
			/*!
				First Scene Node for prerendering should be the active camera
				consistent Camera is needed for culling
			*/
			camWorldPos.set(0, 0, 0);
			if (ActiveCamera)
			{
				ActiveCamera->render();
				camWorldPos = ActiveCamera->getAbsolutePosition();
			}
		}

		inline void CRenderPipeline::renderCamera()
		{
			CurrentRendertime = ESNRP_CAMERA;
			Driver->getOverrideMaterial().Enabled = ((Driver->getOverrideMaterial().EnablePasses & CurrentRendertime) != 0);

			if (LightManager)
				LightManager->OnRenderPassPreRender(CurrentRendertime);

			for (u32 i = 0; i < CameraList.size(); ++i)
				CameraList[i]->render();

			//CameraList.set_used(0);

			if (LightManager)
				LightManager->OnRenderPassPostRender(CurrentRendertime);
		}

		inline void CRenderPipeline::renderLights()
		{
			CurrentRendertime = ESNRP_LIGHT;
			Driver->getOverrideMaterial().Enabled = ((Driver->getOverrideMaterial().EnablePasses & CurrentRendertime) != 0);

			if (LightManager)
			{
				LightManager->OnRenderPassPreRender(CurrentRendertime);
			}
			else
			{
				// Sort the lights by distance from the camera
				core::vector3df camWorldPos(0, 0, 0);
				if (ActiveCamera)
					camWorldPos = ActiveCamera->getAbsolutePosition();

				core::array<DistanceNodeEntry> SortedLights;
				SortedLights.set_used(LightList.size());
				for (s32 light = (s32)LightList.size() - 1; light >= 0; --light)
					SortedLights[light].setNodeAndDistanceFromPosition(LightList[light], camWorldPos);

				SortedLights.set_sorted(false);
				SortedLights.sort();

				for (s32 light = (s32)LightList.size() - 1; light >= 0; --light)
					LightList[light] = SortedLights[light].Node;
			}

			Driver->deleteAllDynamicLights();

			Driver->setAmbientLight(AmbientLight);

			u32 maxLights = LightList.size();

			if (!LightManager)
				maxLights = core::min_(Driver->getMaximalDynamicLightAmount(), maxLights);

			for (u32 i = 0; i < maxLights; ++i)
				LightList[i]->render();

			if (LightManager)
				LightManager->OnRenderPassPostRender(CurrentRendertime);
		}

		inline void CRenderPipeline::renderSkyBoxes()
		{
			CurrentRendertime = ESNRP_SKY_BOX;
			Driver->getOverrideMaterial().Enabled = ((Driver->getOverrideMaterial().EnablePasses & CurrentRendertime) != 0);

			if (LightManager)
			{
				LightManager->OnRenderPassPreRender(CurrentRendertime);
				for (u32 i = 0; i < SkyBoxList.size(); ++i)
				{
					ISceneNode* node = SkyBoxList[i];
					LightManager->OnNodePreRender(node);
					node->render();
					LightManager->OnNodePostRender(node);
				}
			}
			else
			{
				for (u32 i = 0; i < SkyBoxList.size(); ++i)
					SkyBoxList[i]->render();
			}

			//SkyBoxList.set_used(0);

			if (LightManager)
				LightManager->OnRenderPassPostRender(CurrentRendertime);
		}

		inline void CRenderPipeline::renderDefaultNodes()
		{
			CurrentRendertime = ESNRP_SOLID;
			Driver->getOverrideMaterial().Enabled = ((Driver->getOverrideMaterial().EnablePasses & CurrentRendertime) != 0);

			SolidNodeList.sort(); // sort by textures

			if (LightManager)
			{
				LightManager->OnRenderPassPreRender(CurrentRendertime);
				for (u32 i = 0; i < SolidNodeList.size(); ++i)
				{
					ISceneNode* node = SolidNodeList[i].Node;
					LightManager->OnNodePreRender(node);					
					node->render();
					LightManager->OnNodePostRender(node);
				}
			}
			else
			{
				for (u32 i = 0; i < SolidNodeList.size(); ++i) {
					SolidNodeList[i].Node->render();
				}
			}

#ifdef _IRR_SCENEMANAGER_DEBUG
			Parameters.setAttribute("drawn_solid", (s32)SolidNodeList.size());
#endif
			//SolidNodeList.set_used(0);

			if (LightManager)
				LightManager->OnRenderPassPostRender(CurrentRendertime);

		}

		inline void CRenderPipeline::renderShadowNodes()
		{
			CurrentRendertime = ESNRP_SHADOW;
			Driver->getOverrideMaterial().Enabled = ((Driver->getOverrideMaterial().EnablePasses & CurrentRendertime) != 0);

			if (LightManager)
			{
				LightManager->OnRenderPassPreRender(CurrentRendertime);
				for (u32 i = 0; i < ShadowNodeList.size(); ++i)
				{
					ISceneNode* node = ShadowNodeList[i];
					LightManager->OnNodePreRender(node);
					node->render();
					LightManager->OnNodePostRender(node);
				}
			}
			else
			{
				for (u32 i = 0; i < ShadowNodeList.size(); ++i)
					ShadowNodeList[i]->render();
			}

			if (!ShadowNodeList.empty())
				Driver->drawStencilShadow(true, ShadowColor, ShadowColor,
					ShadowColor, ShadowColor);

			//ShadowNodeList.set_used(0);

			if (LightManager)
				LightManager->OnRenderPassPostRender(CurrentRendertime);

		}

		inline void CRenderPipeline::renderTransparentNodes()
		{
			CurrentRendertime = ESNRP_TRANSPARENT;
			Driver->getOverrideMaterial().Enabled = ((Driver->getOverrideMaterial().EnablePasses & CurrentRendertime) != 0);

			TransparentNodeList.sort(); // sort by distance from camera
			if (LightManager)
			{
				LightManager->OnRenderPassPreRender(CurrentRendertime);

				for (u32 i = 0; i < TransparentNodeList.size(); ++i)
				{
					ISceneNode* node = TransparentNodeList[i].Node;
					LightManager->OnNodePreRender(node);
					node->render();
					LightManager->OnNodePostRender(node);
				}
			}
			else
			{
				for (u32 i = 0; i < TransparentNodeList.size(); ++i) {
					TransparentNodeList[i].Node->render();
				}
			}

#ifdef _IRR_SCENEMANAGER_DEBUG
			Parameters.setAttribute("drawn_transparent", (s32)TransparentNodeList.size());
#endif
			//TransparentNodeList.set_used(0);

			if (LightManager)
				LightManager->OnRenderPassPostRender(CurrentRendertime);

		}

		inline void CRenderPipeline::renderTransparentEffectNodes()
		{
			CurrentRendertime = ESNRP_TRANSPARENT_EFFECT;
			Driver->getOverrideMaterial().Enabled = ((Driver->getOverrideMaterial().EnablePasses & CurrentRendertime) != 0);

			TransparentEffectNodeList.sort(); // sort by distance from camera

			if (LightManager)
			{
				LightManager->OnRenderPassPreRender(CurrentRendertime);

				for (u32 i = 0; i < TransparentEffectNodeList.size(); ++i)
				{
					ISceneNode* node = TransparentEffectNodeList[i].Node;
					LightManager->OnNodePreRender(node);
					node->render();
					LightManager->OnNodePostRender(node);
				}
			}
			else
			{
				for (u32 i = 0; i < TransparentEffectNodeList.size(); ++i) {
					TransparentEffectNodeList[i].Node->render();
				}
			}
#ifdef _IRR_SCENEMANAGER_DEBUG
			Parameters.setAttribute("drawn_transparent_effect", (s32)TransparentEffectNodeList.size());
#endif
			//TransparentEffectNodeList.set_used(0);
		}

		inline void CRenderPipeline::unregisterSceneNodes()
		{
			CameraList.set_used(0);
			LightList.set_used(0);
			ShadowNodeList.set_used(0);
			SkyBoxList.set_used(0);
			SolidNodeList.set_used(0);
			TransparentNodeList.set_used(0);
			TransparentEffectNodeList.set_used(0);
		}

		inline void CRenderPipeline::resetDebugAttributes()
		{
			// reset attributes
			Parameters.setAttribute("culled", 0);
			Parameters.setAttribute("calls", 0);
			Parameters.setAttribute("drawn_solid", 0);
			Parameters.setAttribute("drawn_transparent", 0);
			Parameters.setAttribute("drawn_transparent_effect", 0);
		}
	} // end namespace scene
} // end namespace irr