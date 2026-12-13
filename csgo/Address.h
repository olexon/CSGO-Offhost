#pragma once

extern int VEngineClient013;
extern int VGUI_Surface031;
extern int VClientEntityList003;
extern int CCInputAddr;
extern int ClientModeAddr;
extern int CModelRenderAddr;
extern int CVRenderViewAddr;
extern int KeyValuesAddr;

struct SYS_FUNCTION_ADDRESS
{
	void* HookFunction;
	void* XNotify;
	void* memcpy;
	void* memset;
	void* strcpy;
	void* memcmp;
	void* strcmp;
	void* Sleep;
	void* MmIsAddressValid;
	void* FIsMmIoAddress;
	void* GetDetours;
};

struct GAME_ADDRESS_TRANSFER_CSGO
{
	void* WorldToScreenMatrix_f;
	void* GetUserCmd_f;
	void* DrawModelExecute_f;
	void* GetViewAngles_f;
	void* SetViewAngles_f;
	void* GetScreenSize_f;
	void* GetLocalClientNumber_f;
	void* GetClientEntity_f;
	void* GetHighestEntityIndex_f;
	void* isInGame_f;
	void* getPlayerInfo_f;
	void* DrawShader_f;
	void* DrawLine_f;
	void* DrawSetColor_f;
	void* DrawSetTextColor_f;
	void* DrawSetTextPos_f;
	void* DrawSetTextFont_f;
	void* DrawPrintText_f;
	void* DrawOutlinedRect_f;
	void* setupBones_f;
	void* Cbuf_AddText_f;
	void* ForcedMaterialOverride_f;
	void* SetColorModulation_f;
	void* GetTextSize_f;
	void* DrawLineWithColor;
	void* DrawText;
	void* DrawRect;
	void* createRGBA;
	void* DrawBox;
	void* PlayerBox;
	void* GetAsyncKeyState;
	void* GetScreenSize;
	void* isInGame;
	void* GetLocalClientNumber;
	void* GetClientEntity;
	void* GetHighestEntityIndex;
	void* drawCheckBox;
	void* DrawRectWithBorder;
	void* DrawTextWithBG;
	void* PopulateVtables;


};


extern Detour* (*GetDetour)();
extern void(*XNotify)(wchar_t*);
extern void*(*user_memcpy)(void*, void*, size_t);
extern char*(*user_strcpy)(char*, const char*);
extern void*(*user_memset)(void*, int, size_t);
extern int(*user_strcmp)(const char*, const char*);
extern void* (*xbOHookFunction)(Detour* a, void* b, void* c);



extern VMatrix&(*WorldToScreenMatrix_f)(int pVEngineClient013);
extern CUserCmd(*GetUserCmd_f)(int pCCInputAddr, int nSlot, int sequence_number);
extern void(*DrawModelExecute_f)(int pCModelRender, void* ctx, void* state, ModelRenderInfo_t& pInfo, matrix3x4_t* pCustomBoneToWorld);
extern void(*GetViewAngles_f)(int pVEngineClient013, QAngle &angles);
extern void(*SetViewAngles_f)(int VEngineClient013, QAngle &angles);

extern int(*GetScreenSize_f)(int pVEngineClient013, int* width, int* height);
extern int(*GetLocalClientNumber_f)(int SomeStructure);
extern int(*GetClientEntity_f)(int SomeStructure, int clientID);
extern int(*GetHighestEntityIndex_f)(int SomeStructure);
extern int(*isInGame_f)(int pVEngineClient013);
extern int(*getPlayerInfo_f)(int pVEngineClient013, int id, player_info_t* info);
extern void(*DrawShader_f)(int pVGUI_Surface031, int x1, int y1, int x2, int y2);
extern void(*DrawLine_f)(int pVGUI_Surface031, int x1, int y1, int x2, int y2);
extern void(*DrawSetColor_f)(int pVGUI_Surface031, int RGBA);
extern void(*DrawSetTextColor_f)(int pVGUI_Surface031, int r, int g, int b, int a);
extern void(*DrawSetTextPos_f)(int pVGUI_Surface031, int x, int y);
extern void(*DrawSetTextFont_f)(int pVGUI_Surface031, int font);
extern void(*DrawPrintText_f)(int pVGUI_Surface031, const wchar_t *text, int textLen, int drawType);
extern void(*DrawOutlinedRect_f)(int pVGUI_Surface031, int x1, int y1, int x2, int y2);
extern bool(*setupBones_f)(int hax, matrix3x4_t* pBoneToWorldOut, int nMaxBones, int boneMask, float currentTime);
extern void(*Cbuf_AddText_f)(int unk, char* cmd, int localClientNum);
extern void(*ForcedMaterialOverride_f)(int pCModelRenderAddr, IMaterial* mat);
extern void(*SetColorModulation_f)(int pCVRenderView, int blend);
extern void(*GetTextSize_f)(int pVGUI_Surface031, int font, const wchar_t *text, int* wide, int* tall);
extern void(*DrawLineWithColor)(int x0, int y0, int x1, int y1, int col);
extern void(*DrawText)(const wchar_t* msg, int font, int x, int y, int r, int g, int b, int a, bool centered);
extern void(*DrawRect)(int x, int y, int w, int h, int col);
extern int(*createRGBA)(int r, int g, int b, int a);
extern void(*DrawBox)(float x, float y, float width, float height, int RGBA);
extern void(*PlayerBox)(float x, float y, float w, float h, int clr);
extern bool(*GetAsyncKeyState)(int button);
extern int(*GetScreenSize)(int* width, int* height);
extern int(*isInGame)();
extern int(*GetLocalClientNumber)();
extern int(*GetClientEntity)(int id);
extern int(*GetHighestEntityIndex)();
extern void(*drawCheckBox)(float centerX, float centerY, int checkColor, int outlineBoxColor, bool ticked);
extern void(*DrawRectWithBorder)(float x, float y, float width, float height, int lineWidth, int rectColor, int borderColor);
extern void(*DrawTextWithBG)(const char *text, int fontName, float x, float y, int r, int g, int b, int a, bool centered, float menuColor);
extern void(*PopulateVtables)(int* VEngineClient013, int* VGUI_Surface031, int* VClientEntityList003, int* CCInputAddr, int* ClientModeAddr, int* CModelRenderAddr, int* CVRenderViewAddr, int*  KeyValuesAddr);

//LocalFunctions


VMatrix& WorldToScreenMatrix_f_Real(int pVEngineClient013);
CUserCmd GetUserCmd_f_Real(int pCCInputAddr, int nSlot, int sequence_number);
void SetViewAngles_f_Real(int pVEngineClient013, QAngle &angles);
void GetViewAngles_f_Real(int pVEngineClient013, QAngle &angles);
void DrawModelExecute_f_Real(int pCModelRender, void* ctx, void* state, ModelRenderInfo_t& pInfo, matrix3x4_t* pCustomBoneToWorld);

#if defined(DEVELOPERSDEVELOPERSDEVELOPERS)

int GetLocalClientNumber_f_Real(int SomeStructure);
int GetScreenSize_f_Real(int pVEngineClient013, int* width, int* height);
int GetClientEntity_f_Real(int SomeStructure, int clientID);
int GetHighestEntityIndex_f_Real(int  SomeStructure);
int isInGame_f_Real(int pVEngineClient013);
int getPlayerInfo_f_Real(int pVEngineClient013, int id, player_info_t* info);
void DrawShader_f_Real(int pVGUI_Surface031, int x1, int y1, int x2, int y2);
void DrawLine_f_Real(int pVGUI_Surface031, int x1, int y1, int x2, int y2);
void DrawSetColor_f_Real(int pVGUI_Surface031, int RGBA);
void DrawSetTextColor_f_Real(int pVGUI_Surface031, int r, int g, int b, int a);
void DrawSetTextPos_f_Real(int pVGUI_Surface031, int x, int y);
void DrawSetTextFont_f_Real(int pVGUI_Surface031, int font);
void DrawPrintText_f_Real(int pVGUI_Surface031, const wchar_t *text, int textLen, int drawType);
void DrawOutlinedRect_f_Real(int pVGUI_Surface031, int x1, int y1, int x2, int y2);
int GetFontName_f_Real(int pVGUI_Surface031, unsigned int font);
void GetTextSize_f_Real(int pVGUI_Surface031, int font, const wchar_t *text, int* wide, int* tall);
void Cbuf_AddText_f_Real(int unk, char* cmd, int localClientNum);
void SetColorModulation_f_Real(int pCVRenderView, int blend);
void ForcedMaterialOverride_f_Real(int pCModelRenderAddr, IMaterial* mat);
bool setupBones_f_Real(int hax, matrix3x4_t* pBoneToWorldOut, int nMaxBones, int boneMask, float currentTime);

void DrawLineWithColor_Real(int x0, int y0, int x1, int y1, int col);
void DrawText_Real(const wchar_t* msg, int font, int x, int y, int r, int g, int b, int a, bool centered = false);
void DrawRect_Real(int x, int y, int w, int h, int col);
int createRGBA_Real(int r, int g, int b, int a);
void DrawBox_Real(float x, float y, float width, float height, int RGBA);
void PlayerBox_Real(float x, float y, float w, float h, int clr);
bool GetAsyncKeyState_Real(int button);
int GetScreenSize_Real(int* width, int* height);
int isInGame_Real();
int GetLocalClientNumber_Real();
int GetClientEntity_Real(int id);
int GetHighestEntityIndex_Real();
void drawCheckBox_Real(float centerX, float centerY, int checkColor, int outlineBoxColor, bool ticked);
void DrawRectWithBorder_Real(float x, float y, float width, float height, int lineWidth, int rectColor, int borderColor);
void DrawTextWithBG_Real(const char *text, int fontName, float x, float y, int r, int g, int b, int a, bool centered, float menuColor);
void PopulateVtables_Real(int* VEngineClient013, int* VGUI_Surface031, int* VClientEntityList003, int* CCInputAddr, int* ClientModeAddr, int* CModelRenderAddr, int* CVRenderViewAddr, int*  KeyValuesAddr);

#endif

void LoadAddresses();