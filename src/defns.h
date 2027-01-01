#pragma once
struct TextureMipRenderTarget
{
	void* D3D11RenderTargetViewOrDepthStencilView;
	uint64_t field_8;
	uint64_t field_10;
	uint64_t field_18;
	uint64_t field_20;
	uint64_t field_28;
	uint64_t field_30;
	uint64_t field_38;
};

enum TextureFormat : unsigned __int32
{
	TextureFormat_L8_UNORM = 0x1130,
	TextureFormat_A8_UNORM = 0x1131,
	TextureFormat_R8_UNORM = 0x1132,
	TextureFormat_R8_UINT = 0x1133,
	TextureFormat_R16_UINT = 0x1140,
	TextureFormat_R32_UINT = 0x1150,
	TextureFormat_R8G8_UNORM = 0x1240,
	TextureFormat_B4G4R4A4_UNORM = 0x1440,
	TextureFormat_B5G5R5A1_UNORM = 0x1441,
	TextureFormat_B8G8R8A8_UNORM = 0x1450,
	TextureFormat_B8G8R8X8_UNORM = 0x1451,
	TextureFormat_R16_FLOAT = 0x2140,
	TextureFormat_R32_FLOAT = 0x2150,
	TextureFormat_R16G16_FLOAT = 0x2250,
	TextureFormat_R32G32_FLOAT = 0x2260,
	TextureFormat_R11G11B10_FLOAT = 0x2350,
	TextureFormat_R16G16B16A16_FLOAT = 0x2460,
	TextureFormat_R32G32B32A32_FLOAT = 0x2470,
	TextureFormat_BC1_UNORM = 0x3420,
	TextureFormat_BC2_UNORM = 0x3430,
	TextureFormat_BC3_UNORM = 0x3431,
	TextureFormat_D16_UNORM = 0x4140,
	TextureFormat_D24_UNORM_S8_UINT = 0x4250,
	TextureFormat_D16_UNORM_2 = 0x5140,
	TextureFormat_D24_UNORM_S8_UINT_2 = 0x5150,
	TextureFormat_BC4_UNORM = 0x6120,
	TextureFormat_BC5_UNORM = 0x6230,
	TextureFormat_BC6H_SF16 = 0x6330,
	TextureFormat_BC7_UNORM = 0x6432,
	TextureFormat_R16_UNORM = 0x7140,
	TextureFormat_R16G16_UNORM = 0x7250,
	TextureFormat_R10G10B10A2_UNORM_2 = 0x7350,
	TextureFormat_R10G10B10A2_UNORM = 0x7450,
	TextureFormat_D24_UNORM_S8_UINT_3 = 0x8250,
};

enum TextureFlags : unsigned __int32
{
	TextureFlags_DiscardPerFrame = 0x1,
	TextureFlags_DiscardPerMap = 0x2,
	TextureFlags_Managed = 0x4,
	TextureFlags_UserManaged = 0x8,
	TextureFlags_CpuRead = 0x10,
	TextureFlags_LocationMain = 0x20,
	TextureFlags_NoGpuRead = 0x40,
	TextureFlags_AlignedSize = 0x80,
	TextureFlags_EdgeCulling = 0x100,
	TextureFlags_LocationOnion = 0x200,
	TextureFlags_ReadWrite = 0x400,
	TextureFlags_Immutable = 0x800,
	TextureFlags_KeepCpuCopy = 0x1000,
	TextureFlags_TextureRenderTarget = 0x100000,
	TextureFlags_TextureDepthStencil = 0x200000,
	TextureFlags_TextureType1D = 0x400000,
	TextureFlags_TextureType2D = 0x800000,
	TextureFlags_TextureType3D = 0x1000000,
	TextureFlags_TextureType2DArray = 0x10000000,
	TextureFlags_TextureTypeCube = 0x2000000,
	TextureFlags_TextureTypeCubeArray = 0x12000000,
	TextureFlags_TextureTypeMask = 0x13C00000,
	TextureFlags_TextureSwizzle = 0x4000000,
	TextureFlags_TextureNoTiled = 0x8000000,
	TextureFlags_TextureNoSwizzle = 0x80000000,
};

struct Notifier {
	void* vtbl;
	void* prev;
	void* next;
};


struct Texture {
	void* __vftable /*VFT*/;
	uint64_t field_8;
	uint64_t field_10;
	uint64_t field_18;
	Notifier notifier_base;
	uint32_t ActualWidth;
	uint32_t ActualHeight;
	uint32_t AllocatedWidth;
	uint32_t AllocatedHeight;
	uint32_t Width3;
	uint32_t Height3;
	uint32_t Depth;
	uint8_t MipLevel;
	uint8_t Unk55;
	uint8_t Unk56;
	uint8_t Unk57;
	TextureFormat TextureFormat; //Client::Graphics::Kernel::TextureFormat
	TextureFlags Flags;
	uint8_t ArraySize;
	uint8_t field_61;
	uint16_t field_62;
	uint32_t field_64;
	ID3D11Texture2D* D3D11Texture2D;
	ID3D11ShaderResourceView1* D3D11ShaderResourceView;
	uint64_t field_78;
	TextureMipRenderTarget* MipRenderTargets;
	uint64_t field_88;
	uint64_t field_90;
	uint64_t field_98;
	uint64_t field_A0;
	uint64_t field_A8;
	uint64_t field_B0;
	uint64_t field_B8;
	uint64_t field_C0;
};

struct RenderTargetManager {
	void* vtbl;
	void* next;
	Notifier* prev;
	uint64_t field_18;
	Texture* GBuffers[5];
	Texture* Unk48;
	Texture* Shadow;
	Texture* LightDiffuse;
	Texture* LightSpecular;
	Texture* Unk68;
	Texture* DepthStencil;
	Texture* Unk78;
	Texture* Unk80;
	Texture* Unk88;
	Texture* Unk90;
	Texture* SemitransparentGBuffers[5];
	Texture* UnkC0;
	Texture* SemitransparentShadow;
	Texture* SemitransparentLightDiffuse;
	Texture* SemitransparentLightSpecular;
	Texture* UnkE0;
	Texture* UnkE8;
	Texture* UnkF0;
	Texture* UnkF8;
	Texture* Unk100;
	Texture* Unk108;
	Texture* ViewPosition;
	Texture* Unk118;
	Texture* Unk120;
	Texture* Unk128;
	Texture* Unk130;
	Texture* Unk138;
	Texture* Unk140;
	Texture* Unk148;
	Texture* Unk150;
	Texture* Unk158;
	Texture* Unk160[4];
	Texture* Unk180;
	Texture* Unk188[20];
	Texture* Unk228;
	Texture* Unk230[4];
	Texture* Unk250;
	Texture* Unk258;
	Texture* Unk260;
	Texture* Unk268;
	Texture* Unk270;
	Texture* Unk278;
	Texture* Unk280;
	Texture* Unk288;
	Texture* Unk290;
	Texture* Unk298;
	Texture* Unk2A0[3];
	Texture* Unk2B8[2];
	Texture* CharaViewTextures[8];
	Texture* CharaViewGBuffers[5];
	Texture* Unk330;
	Texture* Unk338;
	Texture* Unk340;
	Texture* Unk348;
	Texture* Unk350;
	Texture* Unk358;
	Texture* Unk360;
	Texture* Unk368;
	Texture* ToneAdjustSource;
	Texture* CharaViewSemitransparentGBuffers[5];
	Texture* Unk3A0;
	Texture* Unk3A8;
	Texture* Unk3B0;
	Texture* Unk3B8;
	Texture* Unk3C0;
	Texture* Unk3C8;
	Texture* Unk3D0;
	Texture* Unk3D8;
	Texture* Unk3E0;
	Texture* Unk3E8[2];
	Texture* Unk3F8[2];
	Texture* Unk408[3];
	Texture* Unk420;
	uint32_t Resolution_Width;
	uint32_t Resolution_Height;
	uint32_t ShadowMap_Width;
	uint32_t ShadowMap_Height;
	uint32_t NearShadowMap_Width;
	uint32_t NearShadowMap_Height;
	uint32_t FarShadowMap_Width;
	uint32_t FarShadowMap_Height;
	bool UnkBool_1;
	uint8_t field_449;
	uint16_t field_44A;
	uint32_t field_44C;
	uint64_t field_450;
	uint32_t field_458;
	uint16_t field_45C;
	uint8_t DepthOfFieldSourceIndex;
	uint8_t field_45F;
	uint64_t field_460;
	uint64_t field_468;
	uint64_t field_470;
	uint64_t field_478;
	uint64_t field_480;
	uint64_t field_488;
	uint64_t field_490;
	uint64_t field_498;
	uint64_t field_4A0;
	Texture* Unk4A8;
	Texture* Unk4B0;
	uint64_t field_4B8;
	Texture* Unk4C0;
	Texture* Unk4C8;
	Texture* Unk4D0;
	Texture* Unk4D8;
	Texture* Unk4E0;
	Texture* Unk4E8;
	uint64_t field_4F0;
	uint64_t field_4F8;
	uint64_t field_500;
	uint64_t field_508;
	uint64_t field_510;
	uint64_t field_518;
	uint64_t field_520;
	Texture* Unk528;
	Texture* Unk530;
	uint64_t field_538;
	Texture* Unk540;
	Texture* Unk548;
	Texture* Unk550;
	Texture* Unk558;
	Texture* Unk560;
	Texture* Unk568;
	Texture* SwapChainBackBuffer;
	Texture* SwapChainDepthStencil;
	Texture* Unk580;
	Texture* Unk588;
	Texture* Unk590;
	Texture* Unk598;
	Texture* Unk5A0;
	Texture* Unk5A8;
	Texture* Unk5B0;
	Texture* Unk5B8;
	Texture* Unk5C0;
	Texture* Unk5C8;
	Texture* Unk5D0;
	Texture* Unk5D8;
	Texture* Unk5E0;
	Texture* Unk5E8;
	Texture* Unk5F0;
	Texture* DepthHistory0;
	Texture* DepthHistory1;
	Texture* Unk608;
	Texture* Unk610;
	Texture* Unk618;
	Texture* Unk620;
	Texture* Unk628;
	Texture* Unk630;
	Texture* Unk638;
	Texture* Unk640;
	Texture* Unk648;
	Texture* Velocity;
	Texture* Unk658;
	Texture* Unk660;
	Texture* DepthOfFieldSource0;
	Texture* DepthOfFieldSource1;
	Texture* DepthOfFieldCocLut;
	Texture* DepthOfFieldEffectMask;
	Texture* Unk688;
	Texture* Unk690;
	Texture* Unk698;
	int64_t Unk6A0;
	int64_t Unk6A8;
	uint64_t field_6B0;
	uint64_t field_6B8;
	uint64_t field_6C0;
	uint64_t field_6C8;
	uint64_t field_6D0;
	uint64_t field_6D8;
	uint64_t field_6E0;
	uint64_t field_6E8;
	uint64_t field_6F0;
	uint64_t field_6F8;
	uint16_t field_700;
	uint16_t RenderHeight;
	uint16_t MaxRenderHeight;
	uint16_t MinRenderHeight;
	uint64_t field_708;
	float FrametimeAverage;
	uint32_t field_714;
	uint32_t field_718;
	float UpscalerRenderScale;
	float GraphicsRezoScale;
	float GraphicsRezoScaleY;
	uint64_t field_728;
	bool(__fastcall* RenderSizeCallback)(uint32_t*, uint32_t*, uint32_t*, uint32_t*);
	uint64_t field_738;
};