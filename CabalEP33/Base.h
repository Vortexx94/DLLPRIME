#pragma once
#include <Windows.h>
#include <unordered_map>
#include <memory>
#include <string>
#include <vector>
#include <fstream>
#include <map>

//#define DEV_MODE
#define XIGNCODE_VERSION_NA
//#define XIGNCODE_LOAD_X3_XEM

#define SETTING_XOR { 0x92 , 0x65 , 0x67 , 0x57 }
#define SETTING_VERSION 270
#define SETTING_MAGICKEY 583120283

#define DEV_MODEWndName "Cabal Prime EP35 DEV MODE"
#define WndName "Cabal Prime EP35"

#define SETTING_IP XorStr("158.69.201.53")
#define port_1 35002	//ChatNode
#define	port_2 35001	//Agent-Shop
#define	port_3 38109	//StunSvr
#define	port_4 0

#define CONTROL_PICKUPITEM VK_F5	//Auto loot
#define CONTROL_AUTOQUEST VK_F6		//Auto quest

#ifndef GLOBALFLAGS_H
#define GLOBALFLAGS_H

extern bool PickupItem;
extern bool AutoQuest;
#endif