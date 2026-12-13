#include "csgo.h"

Vars MenuVars;
int MenuIndex = 0;

bool bAimbot = false;
bool bAimkey = false;
bool bAutoShoot = false;
bool ESPStatus = false;
bool b2DBoxes = false;
bool bSnaplines = false;
bool bSpinbot = false;
bool bCompensateRecoil = false;
bool bPrioritized[30] = { 0 };
bool bBhop = false;
bool bNames = false;
bool bSkeleton = false;
bool bActiveWeapon = false;
bool bEntityESP = false;
bool bShowImpacts = false;
bool bDrawWireframe = false;
bool bDisableFog = false;
bool bCollideWireframe = false;
bool bDrawRenderBoxes = false;
bool bDrawHealth = false;
bool bDrawArmor = false;
bool bTeamCheck = false;
bool bEngineRadar = false;

void addMenu(const char* Name, int Index, int Previous = -1)
{
	MenuVars.Menu_Title[Index] = Name;
	MenuVars.currentOption[Index] = Index;
	MenuVars.previousMenu[Index] = Previous;
	MenuVars.currentOption[Index] = 0;
	MenuIndex = Index;
}

void addArray(const char* Name, char **Array = NULL, int ArraySize = NULL, int *ArrayCur = 0, void(*Function)(int) = NULL)
{
	int Index = MenuVars.optionCount[MenuIndex];
	MenuVars.Option_Text[MenuIndex][Index] = Name;
	//
	MenuVars.Option_Function[MenuIndex][Index] = (void(*)(int, int)) Function;
	MenuVars.Option_Toggle[MenuIndex][Index] = NULL;
	MenuVars.Option_Param1[MenuIndex][Index] = NULL;
	MenuVars.Option_ToggleArr[MenuIndex][Index] = Array;
	MenuVars.Option_ToggleArr_Size[MenuIndex][Index] = ArraySize;
	MenuVars.Option_ToggleArr_Cur[MenuIndex][Index] = ArrayCur;
	MenuVars.optionCount[MenuIndex]++;
}

void addOption(const char* Name, bool* Toggle = NULL, void* Function = NULL, int Param = -1, int Param2 = -1)
{
	int Index = MenuVars.optionCount[MenuIndex];
	MenuVars.Option_Text[MenuIndex][Index] = Name;
	MenuVars.Option_Function[MenuIndex][Index] = (void(*)(int, int)) Function;
	MenuVars.Option_Toggle[MenuIndex][Index] = Toggle;
	MenuVars.Option_Param1[MenuIndex][Index] = Param;
	MenuVars.Option_Param2[MenuIndex][Index] = Param2;
	MenuVars.optionCount[MenuIndex]++;
}

void openSub(int Menu, int client = NULL)
{
	MenuVars.currentMenu = Menu;
}

void playerSub(int player)
{
	player_info_t pinfo;
	getPlayerInfo_f(VEngineClient013, player, &pinfo);
	if (user_strcmp(pinfo.name, "")) {
		MenuVars.currentMenu = (CLIENTS + 1) + player;
	}
}

void AddPlayerMenu(int i)
{
	addMenu("Player", i + (CLIENTS + 1), CLIENTS);
	addOption("Prioritize", &bPrioritized[i], NULL);
}

void updateCvar(int cvar)
{
	if (cvar == FOV)
	{
		if (*(float*)0x88721384 >= (float)174)
			*(float*)0x88721384 = (float)64;
		else
			*(float*)0x88721384 += (float)10;

		char FOVText[0x50] = { 0 };
		_snprintf(FOVText, 0x50, "FOV <%.0f>", *(float*)0x88721384);
		MenuVars.Option_Text[MISC][FOV] = FOVText;
	}
	else if (cvar == IMPACTS)
		*(int*)0x88730794 = bShowImpacts ? 2 : 0;
	else if (cvar == WIREFRAME)
		*(int*)0x886BECA8 = bDrawWireframe ? 2 : 1;
	else if (cvar == FOG)
		*(int*)0x88724724 = bDisableFog ? 0 : 1;
	else if (cvar == RENDERBOXES)
		*(int*)0x886C1D08 = bDrawRenderBoxes ? 2 : 0;
	else if (cvar == COLLIDE)
		*(int*)0x886BEA04 = bCollideWireframe ? 1 : 0;
}

void setupMenu() {
	addMenu("xbOffline", MAIN);
	addOption("Aimbot", NULL, openSub, AIMBOT);
	addOption("Visuals", NULL, openSub, ESP);
	addOption("Misc", NULL, openSub, MISC);
	addOption("Say", NULL, openSub, SAY);
	addOption("Namechanger", NULL, openSub, NAMES);
	//addOption("Client List", NULL, openSub, CLIENTS);

	addMenu("Aimbot", AIMBOT, 0);
	addOption("Aimbot Status", &bAimbot);
	addOption("Aimkey (LT)", &bAimkey);
	addOption("Auto Shoot", &bAutoShoot);
	addOption("Compensate Recoil", &bCompensateRecoil);

	addMenu("Visuals", ESP, 0);
	addOption("ESP Master Switch", &ESPStatus);
	addOption("Ignore Teammates", &bTeamCheck);
	addOption("Draw Names", &bNames);
	addOption("Draw Boxes", &b2DBoxes);
	addOption("Draw Health", &bDrawHealth);
	addOption("Draw Armor", &bDrawArmor);
	addOption("Draw Snaplines", &bSnaplines);
	addOption("Draw Bones", &bSkeleton);
	addOption("Draw Active Weapon", &bActiveWeapon);
	addOption("Draw Entities", &bEntityESP);
	addOption("Engine Radar", &bEngineRadar);

	addMenu("Misc", MISC, 0);
	addOption("Auto BHop", &bBhop);
	addOption("FOV <64>", NULL, updateCvar, FOV);
	addOption("Show Impacts", &bShowImpacts, updateCvar, IMPACTS);
	addOption("Draw Wireframe", &bDrawWireframe, updateCvar, WIREFRAME);
	addOption("Draw Render Boxes", &bDrawRenderBoxes, updateCvar, RENDERBOXES);
	addOption("Collide Wireframe", &bCollideWireframe, updateCvar, COLLIDE);
	addOption("Disable Fog", &bDisableFog, updateCvar, FOG);

	addMenu("Say", SAY, 0);
	addOption("Visit EZfrags", NULL, Say, (int)"Visit www.EZfrags.co.uk for the finest public & private CS:GO cheats", 0);
	addOption("noob", NULL, Say, (int)"Stop being a noob! Get good with www.EZfrags.co.uk", 0);
	addOption("i'm not", NULL, Say, (int)"I'm not using www.EZfrags.co.uk, you're just bad", 0);
	addOption("pwned", NULL, Say, (int)"You just got pwned by EZfrags, the #1 CS:GO cheat", 0);
	addOption("if i", NULL, Say, (int)"If I was cheating, I'd use www.EZfrags.co.uk", 0);
	addOption("do better", NULL, Say, (int)"Think you could do better? Not without www.EZfrags.co.uk", 0);
	addOption("Custom Entry", NULL, Say, 0, 1);

	addMenu("Namechanger", NAMES, 0);
	addOption("arpac", NULL, changeName, (int)"arpac", 0);
	addOption("m0nsterJ", NULL, changeName, (int)"m0nsterJ", 0);
	addOption("swissguy", NULL, changeName, (int)"swissguy", 0);
	addOption("badster", NULL, changeName, (int)"badster", 0);
	addOption("zim", NULL, changeName, (int)"zim", 0);
	addOption("Your Gamertag", NULL, changeName, 0, 1);
	addOption("Custom Entry", NULL, changeName, 0, 2);

	//addMenu("Clients", CLIENTS, 0);
	//addOption("Not Connected", NULL, &playerSub, 0);
	//addOption("Not Connected", NULL, &playerSub, 1);
	//addOption("Not Connected", NULL, &playerSub, 2);
	//addOption("Not Connected", NULL, &playerSub, 3);
	//addOption("Not Connected", NULL, &playerSub, 4);
	//addOption("Not Connected", NULL, &playerSub, 5);
	//addOption("Not Connected", NULL, &playerSub, 6);
	//addOption("Not Connected", NULL, &playerSub, 7);
	//addOption("Not Connected", NULL, &playerSub, 8);
	//addOption("Not Connected", NULL, &playerSub, 9);
	//
	//for (int i = 0; i < 10; i++)
	//{
	//	AddPlayerMenu(i);
	//}
}