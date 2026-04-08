// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

#ifndef __C_D3D9_EFFECT_MATRIX_HELPER_H_INCLUDED__
#define __C_D3D9_EFFECT_MATRIX_HELPER_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include <d3d9types.h>
#include "irrString.h"
#include "irrMap.h"
#include "vector3d.h"
#include "matrix4.h"
#include "irrTypes.h"
#include "SLight.h"

namespace irr
{
	namespace video
	{
		class CD3D9EffectMatrixHelper
		{
		private:
			CD3D9EffectMatrixHelper()
			{};
			~CD3D9EffectMatrixHelper()
			{};
		public:
			// CubeMapFace: 0=+X, 1=-X, 2=+Y, 3=-Y, 4=+Z, 5=-Z
			static const core::matrix4 getCubeMapViewMatrix(const core::vector3df& position, int face)
			{
				core::vector3df target, up;
				switch (face)
				{
				case 0: // +X
					target = position + core::vector3df(1, 0, 0);
					up = core::vector3df(0, -1, 0);
					break;
				case 1: // -X
					target = position + core::vector3df(-1, 0, 0);
					up = core::vector3df(0, -1, 0);
					break;
				case 2: // +Y
					target = position + core::vector3df(0, 1, 0);
					up = core::vector3df(0, 0, 1);
					break;
				case 3: // -Y
					target = position + core::vector3df(0, -1, 0);
					up = core::vector3df(0, 0, -1);
					break;
				case 4: // +Z
					target = position + core::vector3df(0, 0, 1);
					up = core::vector3df(0, -1, 0);
					break;
				case 5: // -Z
					target = position + core::vector3df(0, 0, -1);
					up = core::vector3df(0, -1, 0);
					break;
				default:
					target = position + core::vector3df(0, 0, 1);
					up = core::vector3df(0, -1, 0);
					break;
				}
				core::matrix4 view;
				view.buildCameraLookAtMatrixLH(position, target, up);
				return view;
			}

			static const core::matrix4 getViewMatrixByLightInfo(const video::SLight& light)
			{
				core::vector3df lightDirection = light.Direction;
				lightDirection.normalize();
				core::vector3df referenceUp(0, 1, 0);

				// Falls Richtung zu nah an der Referenzachse ist, andere nehmen
				if (fabs(lightDirection.dotProduct(referenceUp)) > 0.99f) {
					referenceUp.set(0, 0, 1);
				}

				// Berechne den Right-Vektor
				core::vector3df right = lightDirection.crossProduct(referenceUp);
				right.normalize();

				// Der Up-Vektor steht nun exakt 90° zur Blickrichtung
				core::vector3df upVector = right.crossProduct(lightDirection);
				upVector.normalize();

				// Erstelle die View-Matrix basierend auf der Lichtposition und -richtung
				core::matrix4 viewMatrix;
				const core::vector3df target = light.Position + lightDirection;// * light.Radius; // Zielpunkt basierend auf der Richtung
				viewMatrix.buildCameraLookAtMatrixLH(light.Position, target, upVector);

				return viewMatrix;
			}

			static const core::matrix4 getProjectionMatrixByLightInfo(const video::SLight& light)
			{
				core::matrix4 projectionMatrix;
				const float nearPlane = 1.0f;
				const float farPlane = core::min_(light.Radius * 2.0f, sqrtf(FLT_MAX)); // Abhängig von der Lichtreichweite

				if (light.Type == video::ELT_SPOT) {
					const f32 fov = light.OuterCone * core::DEGTORAD; // Konvertiere Grad in Radiant
					constexpr f32 aspectRatio = 4.0f / 3.0f;
					projectionMatrix.buildProjectionMatrixPerspectiveFovLH(fov, aspectRatio, nearPlane, farPlane); //spotlight
				}
				else if (light.Type == video::ELT_DIRECTIONAL) {
					projectionMatrix.buildProjectionMatrixOrthoLH(light.Radius, light.Radius, nearPlane, farPlane); //directional light
				}
				else if (light.Type == video::ELT_POINT) {
					const f32 fov = core::PI / 2.0f; // 90 Grad für Punktlicht
					constexpr f32 aspectRatio = 1.0f;
					projectionMatrix.buildProjectionMatrixPerspectiveFovLH(fov, aspectRatio, nearPlane, farPlane); //point light
				}
				else
				{
					return core::matrix4();
				}

				return projectionMatrix;
			}

			static const core::matrix4 getWorldMatrixByLightInfo(const video::SLight& light)
			{
				core::matrix4 worldMatrix;
				worldMatrix.makeIdentity();

				// Translation: Lichtposition
				worldMatrix.setTranslation(light.Position);

				// Rotation: Richtung des Lichts (nur relevant für Spot/Directional)
				if (light.Type == video::ELT_SPOT || light.Type == video::ELT_DIRECTIONAL)
				{
					core::vector3df forward = light.Direction;
					forward.normalize();

					core::vector3df up(0, 1, 0);
					if (fabs(forward.dotProduct(up)) > 0.99f)
						up.set(0, 0, 1);

					core::vector3df right = forward.crossProduct(up);
					right.normalize();
					up = right.crossProduct(forward);

					// Baue Rotationsmatrix aus Basisvektoren
					worldMatrix[0] = right.X; worldMatrix[1] = right.Y; worldMatrix[2] = right.Z;
					worldMatrix[4] = up.X;    worldMatrix[5] = up.Y;    worldMatrix[6] = up.Z;
					worldMatrix[8] = forward.X; worldMatrix[9] = forward.Y; worldMatrix[10] = forward.Z;
				}

				return worldMatrix;
			}

		};
	} // end namespace video
} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __C_D3D9_EFFECT_MATRIX_HELPER_H_INCLUDED__
