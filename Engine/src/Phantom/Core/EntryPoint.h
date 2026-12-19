#pragma once

// Include this header from exactly one .cpp in the client application, and
// implement Phantom::CreateApplication there. The engine owns main().

#include "Phantom/Core/Application.h"

int main(int argc, char** argv)
{
	auto app = Phantom::CreateApplication({ argc, argv });
	app->Run();
	return 0;
}
