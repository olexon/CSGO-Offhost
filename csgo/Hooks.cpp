#include "csgo.h"
#include "Functions.h"

Detour PaintTraverseDetour;
PaintTraverseStub PaintTraverseOriginal;
void PaintTraverseHook(void* _this, void* unk, unsigned int vguiPanel, bool forceRepaint, bool allowForce)
{
	updateStructs();

	renderMenu();

	if (IsInGame())
	{
		int width, height;
		GetScreenSize(&width, &height);

		if (LocalPlayer)
		{
			if (LocalPlayer->m_bIsScoped())
			{
				DrawLineWithColor_Real(width / 2, 0, width / 2, height, createRGBA(15, 15, 15, 255));
				DrawLineWithColor_Real(0, height / 2, width, height / 2, createRGBA(15, 15, 15, 255));
				*(int*)0x887232D4 = 0x00;
				*(int*)0x8870C7A4 = 0x00;
			}
			else
			{
				*(int*)0x887232D4 = 0x01;
				*(int*)0x8870C7A4 = 0x01;
			}
		}

		for (int i = 0; i < g_EntityList->GetHighestEntityIndex(); i++)
		{
			__try
			{
				CBaseEntity* Entity = g_EntityList->GetClientEntity(i);
				IClientNetworkable* pNetworkable;
				ClientClass* Client;
				if (Entity)
				{
					pNetworkable = g_EntityList->GetClientNetworkable(i);
					Client = pNetworkable->GetClientClass();
					const char* entityName = GetEntityName(Client->m_ClassID);

					if (!pNetworkable->IsDormant() && Entity != LocalPlayer && strcmp(entityName, ""))
					{
						Vector Origin = Entity->GetOrigin();
						Vector Screen, top, bottom;

						if (Origin.y == 0x00)
							continue;

						Vector max = GetCollideable((int)Entity)->OBBMaxs();
						Vector min = GetCollideable((int)Entity)->OBBMins();
						Vector top3D = Origin + Vector(0, 0, max.z);
						Vector bottom3D = Origin + Vector(0, 0, min.z);

						if (WorldToScreen(Origin, Screen) &&
							WorldToScreen(top3D, top) &&
							WorldToScreen(bottom3D, bottom))
						{
							float eheight = (Screen.y - top.y);
							float ewidth = eheight / 4.f;

							player_info_t pinfo;
							if (!Entity->GetHealth() <= 0 && !Entity->GetAlive())
								getPlayerInfo_f(VEngineClient013, i, &pinfo);

							struct bbox {
								float x, y, w, h;
							};

							bbox player_box;
							GetBox(Entity, player_box.x, player_box.y, player_box.w, player_box.h);

							if (ESPStatus)
							{
								if (i <= 64) //Entity is player
								{
									if (bTeamCheck && !Entity->IsEnemy())
										continue;

									if (!Entity->GetHealth() <= 0 && !Entity->GetAlive())
									{
										int espColor = !Entity->IsEnemy() ? 0x00FF00FF : 0xFF0000FF;
										
										if (bSnaplines)
											DrawLineWithColor(player_box.x + (player_box.w / 2), player_box.y + player_box.h, width / 2, height, espColor);
										if (bNames) 
										{
											int w, h;
											GetTextSize(pinfo.name, 0xB7, w, h);
											DrawText(GetWC(pinfo.name), 0xB7, player_box.x + (player_box.w / 2), player_box.y - h, 0xFF, 0xFF, 0xFF, 0xFF, true);
										}
										if (bActiveWeapon)
										{
											char weaponText[0x52] = { 0 };
											_snprintf(weaponText, 0x52, "%s", Entity->GetActiveWeapon());

											int w, h;
											GetTextSize(weaponText, 0xB7, w, h);

											int offset = bDrawArmor ? 5 : 2;
											DrawText(GetWC(weaponText), 0xB7, player_box.x + (player_box.w / 2), (player_box.y + player_box.h) + offset, 0xFF, 0xFF, 0xFF, 0xFF, true);
										}

										DrawEntity(Entity, espColor);

										if (bSkeleton)
											DrawSkeleton(Entity, espColor);

									}
								}
								else
								{
									if (bEntityESP)
										DrawText(GetWC(entityName), 0xB7, top.x, top.y - 17, 0xFF, 0xFF, 0xFF, 0xFF, true);
								}
							}
						}
					}
				}
			}
			__except (1)
			{
			}
		}
	}

	PaintTraverseOriginal(_this, unk, vguiPanel, forceRepaint, allowForce);
}

Detour CreateMoveDetour;
CreateMoveStub CreateMoveOriginal;
bool CreateMoveHook(int pClientModeAddr, float flInputSampleTime, CUserCmd* cmd)
{
	printf("%X\n", Client);
	if (IsInGame())
	{
		for (int i = 0; i < g_EntityList->GetHighestEntityIndex(); i++)
		{
			__try {
				CBaseEntity* Entity = g_EntityList->GetClientEntity(i);
				IClientNetworkable* pNetworkable;
				ClientClass* Client;
				if (Entity) {
					pNetworkable = g_EntityList->GetClientNetworkable(i);
					Client = pNetworkable->GetClientClass();
				}

				//printf("%X\n", LocalPlayer);

				if (bAimbot) {
					if (!pNetworkable->IsDormant() && !EntityIsInvalid(Entity) && Entity->IsEnemy()) {
						Vector aimPos = Entity->GetPredicted(GetBonePosition((int)Entity, 5));
						Vector FinalAngles = vectoangles(aimPos - LocalPlayer->GetEyePosition());
						QAngle aim_angle = QAngle(FinalAngles.x, FinalAngles.y, FinalAngles.z);
						QAngle AimPunch = LocalPlayer->GetPunch();

						if (bCompensateRecoil) {
							aim_angle.x -= AimPunch.x * 2.f;
							aim_angle.y -= AimPunch.y * 2.f;
						}

						if (Entity->IsVisible(5)) {
							if (!bAimkey || GetAsyncKeyState(0x1337) || LocalPlayer->m_bIsScoped()) {
								cmd->viewangles = aim_angle;

								if (bAutoShoot) {
									if (cmd->command_number != 0) {
										if (cmd->command_number & 1)
											cmd->buttons &= ~IN_ATTACK;
										else
											cmd->buttons |= IN_ATTACK;
									}
								}
							}
						}
					}
				}

				if (bEngineRadar && Entity && i >= 1 && i <= 64)
					*(bool*)((DWORD)Entity + 0x925) = true;

				//BunnyHop
				if (bBhop) {
					if ((cmd->buttons & IN_JUMP) && !(LocalPlayer->GetFlags() & FL_ONGROUND))
						cmd->buttons &= ~IN_JUMP;
				}
			}
			__except (1) {
			}
		}
	}

	return CreateMoveOriginal(pClientModeAddr, flInputSampleTime, cmd);
}

bool shootLocal = false;

Detour XamInputGetStateDetour;
XamInputGetStateStub XamInputGetStateOriginal;
DWORD XamInputGetStateHook(DWORD dwUserIndex, DWORD r4, PXINPUT_STATE pState)
{
	DWORD dwResult = XamInputGetStateOriginal(dwUserIndex, r4, pState);

	if (dwUserIndex != 0 || dwResult != 0)
		return dwResult;

	if (MenuVars.isOpen) {
		pState->Gamepad.wButtons &= ~XINPUT_GAMEPAD_DPAD_UP;
		pState->Gamepad.wButtons &= ~XINPUT_GAMEPAD_DPAD_DOWN;
		pState->Gamepad.wButtons &= ~XINPUT_GAMEPAD_DPAD_LEFT;
		pState->Gamepad.wButtons &= ~XINPUT_GAMEPAD_DPAD_RIGHT;
		pState->Gamepad.wButtons &= ~XINPUT_GAMEPAD_A;
		pState->Gamepad.wButtons &= ~XINPUT_GAMEPAD_B;
	}

	return dwResult;
}

void ForceMaterial(IMaterial* material, int color)
{
	if (material != NULL)
	{
		SetColorModulation_f(CVRenderViewAddr, color);
		ForcedMaterialOverride_f(CModelRenderAddr, material);
	}
}

#include <string>
#define strenc( s ) ( s )

IMaterial* visible_flat;

Detour DrawModelExecuteDetour;
DrawModelExecuteStub DrawModelExecuteOriginal;
void DrawModelExecuteHook(int pCModelRenderAddr, void* context, void* state, ModelRenderInfo_t& info, matrix3x4_t* pCustomBoneToWorld)
{
	//was going to do chams and stuff but never got around to fully doing it
	__try {
		if (isInGame_f(VEngineClient013) && LocalPlayer)
		{
			if (info.pModel)
			{
				CBaseEntity* pModelEntity = (CBaseEntity*)g_EntityList->GetClientEntity(info.entity_index);
				if (pModelEntity && pModelEntity->GetAlive() && !pModelEntity->GetDormant())
				{
					int render_color_hidden = pModelEntity->GetTeam() == LocalPlayer->GetTeam() ? createRGBA(72, 219, 75, 255) : createRGBA(232, 209, 32, 255);
					int render_color_visible = pModelEntity->GetTeam() == LocalPlayer->GetTeam() ? createRGBA(84, 167, 255, 255) : createRGBA(200, 60, 60, 255);

					ForceMaterial(visible_flat, render_color_visible);


				}
			}
		}
		DrawModelExecuteOriginal(pCModelRenderAddr, context, state, info, pCustomBoneToWorld);
	}
	__except (1) {
	}
}