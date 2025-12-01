#pragma once
#include "Base.h"
#include "PacketManager/ProtosDef.h"

#define USE_CUSTOM_VERSION
#define USE_CUSTOM_MAGICKEY
#define USE_CUSTOM_XORKEY

namespace GameVersion
{
	static const BYTE vXorKeys[] = SETTING_XOR;
	static const unsigned int GAMEVERSION = SETTING_VERSION;
	static const unsigned int GAMEMAGICKEY = SETTING_MAGICKEY;

	void SendGameVersion();
	int __fastcall RecvGameVersion(void* This);
	int __fastcall GetMagicKey(void* This);
	DWORD DecryptXOR(DWORD* pdw);

	void SetHooks();
}