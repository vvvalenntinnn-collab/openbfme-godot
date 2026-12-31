// OpenBFME. GPL-3.0.
#pragma once
#include "GodotDevice/GodotTiming.h"

namespace godot
{
// Nested wall times on the loading thread. A material build includes its texture work.
// Resource creation times measure submission, not the GPU's asynchronous execution.
struct LoadProfile
{
	inline static thread_local LoadProfile *active = nullptr;
	LoadProfile *previous = active;
	double shader = 0;
	// A factory miss can still reuse a live shader from another instancer.
	int shaderMisses = 0, shaderCreations = 0;
	int materials = 0, firstBindings = 0, textureBindings = 0;
	double materialNew = 0, firstBind = 0, reuseBind = 0, parameters = 0;
	double prototype = 0, mesh = 0, geometry = 0, material = 0, decode = 0, texture = 0;
	// Subsets of the W3D texture total. Packed JPEG includes its companion PNG read and merge.
	double sourceRead = 0, dds = 0, tga = 0, packed = 0, mipmaps = 0, reduction = 0, recolor = 0;
	LoadProfile() { active = this; }
	~LoadProfile() { active = previous; }
};
struct LoadTimer
{
	double LoadProfile::*field;
	double start;
	explicit LoadTimer(double LoadProfile::*counter) : field(counter), start(LoadProfile::active ? timing::nowMs() : 0) {}
	void finish()
	{
		if (field && LoadProfile::active)
		{
			auto &total = LoadProfile::active->*field;
			total = timing::sumMs(total, timing::elapsedMs(start));
		}
		field = nullptr;
	}
	~LoadTimer() { finish(); }
};
} // namespace godot
