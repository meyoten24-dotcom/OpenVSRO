#pragma once

struct sPluginCreateInfo;

// The plugins that follow the BS_WIRE_PTR fields of the console's records (pModule, pMachine,
// ...) link PluginWirePtr.cpp, which takes the place of BSLib's WirePtr.cpp and asks the
// console's table. CreatePlugin calls this before anything reads such a field.
void PluginWirePtr_Init(const sPluginCreateInfo* pInfo);
