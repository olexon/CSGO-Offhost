#pragma once


typedef void* (*CreateInterfaceFn)(const char *pName, int *pReturnCode);

extern VMatrix& WorldToScreenMatrix();
extern void updateStructs();
extern Vector vectoangles(Vector Angles);
extern bool WorldToScreen(const Vector &origin, Vector &screen);
extern CreateInterfaceFn resolveImport(HMODULE module);
extern void* get_interface(CreateInterfaceFn f, const char* szInterfaceVersion);
extern bool EntityIsInvalid(CBaseEntity* Entity);
extern const wchar_t *GetWC(const char *c);
extern void GetTextSize(const char* text, int font, int& width, int& height);
extern ICollideable* GetCollideable(int Entety);
extern Vector GetBonePosition(DWORD EntityPtr, int BoneIndex);
extern void renderMenu();
extern void updatePlayerList();
extern void DrawSkeleton(CBaseEntity* entity, int color);
extern float menuColor;
extern void Say(char* text, int);
extern void changeName(char* text, int originalGT);
extern const char* GetEntityName(int WeaponID);
extern const char* GetWeaponName(int weaponId);
extern bool(*IsInGame)();
extern void DrawEntity(CBaseEntity* entity, int color);

inline bool GetBox(CBaseEntity* pEntity, float &x, float &y, float &w, float &h) {
	// Variables
	Vector  vOrigin, min, max, sMin, sMax, sOrigin,
		flb, brt, blb, frt, frb, brb, blt, flt;
	float left, top, right, bottom;

	// Get the locations
	vOrigin = pEntity->GetOrigin();
	min = GetCollideable((int)pEntity)->OBBMins() + vOrigin;
	max = GetCollideable((int)pEntity)->OBBMaxs() + vOrigin;

	// Points of a 3d bounding box
	Vector points[] = { Vector(min.x, min.y, min.z),
		Vector(min.x, max.y, min.z),
		Vector(max.x, max.y, min.z),
		Vector(max.x, min.y, min.z),
		Vector(max.x, max.y, max.z),
		Vector(min.x, max.y, max.z),
		Vector(min.x, min.y, max.z),
		Vector(max.x, min.y, max.z) };

	// Get screen positions
	if (!WorldToScreen(points[3], flb) || !WorldToScreen(points[5], brt)
		|| !WorldToScreen(points[0], blb) || !WorldToScreen(points[4], frt)
		|| !WorldToScreen(points[2], frb) || !WorldToScreen(points[1], brb)
		|| !WorldToScreen(points[6], blt) || !WorldToScreen(points[7], flt))
		return false;

	// Put them in an array (maybe start them off in one later for speed?)
	Vector arr[] = { flb, brt, blb, frt, frb, brb, blt, flt };

	// Init this shit
	left = flb.x;
	top = flb.y;
	right = flb.x;
	bottom = flb.y;

	// Find the bounding corners for our box
	for (int i = 1; i < 8; i++) {
		if (left > arr[i].x)
			left = arr[i].x;
		if (bottom < arr[i].y)
			bottom = arr[i].y;
		if (right < arr[i].x)
			right = arr[i].x;
		if (top > arr[i].y)
			top = arr[i].y;
	}

	// Width / height
	x = left;
	y = top;
	w = right - left;
	h = bottom - top;

	return true;
}

enum Entities_t : int {
	/* pistols */
	DesertEagle = 36,
	Glock18 = 202,
	DualBerettas = 196,
	P250 = 215,
	Tec9 = 225,
	P2000 = 203,
	FiveSeven = 198,

	/* heavy */
	Nova = 213,
	XM1014 = 229,
	SawedOff = 217,
	M249 = 204,
	Negev = 212,
	Mag7 = 208,

	/* smgs */
	MAC10 = 207,
	MP7 = 210,
	UMP45 = 227,
	P90 = 216,
	PPBizon = 192,
	MP9 = 211,

	/* rifles */
	Famas = 197,
	M4A4 = 206,
	SSG08 = 223,
	AUG = 190,
	AWP = 191,
	SCAR20 = 218,
	GalilAR = 201,
	AK47 = 1,
	SG553 = 222,
	G3SG1 = 199,

	/* grenades */
	Molotov = 88,
	IncendiaryGrenade = 80,
	HEGrenade = 78,
	Flashbang = 60,
	SmokeGrenade = 121,
	Decoy = 37,

	/* other */
	Zeus = 224,
	C4Explosive = 27,
	Bomb = 99,
	Chicken = 40,
	Hostage = 79,
	Player = 32
};