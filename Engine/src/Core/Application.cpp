#include <iostream>
#include "Aether/Core/Application.h"

namespace Aether 
{
	Application::Application()
	{
		std::cout << "Application Created \n";
	}

	Application:: ~Application()
	{
		std::cout << "Application Destroyed \n";
	}

	void Application::Initialize()
	{
		std::cout << "Initializing Enngine...\n";
	}

	void Application::Shutdown()
	{
		std::cout << "Shutting down Engine...\n";
	}

	void Application::Run()
	{
		Initialize();
		std::cout << "Running AetherEngine...\n";
		Shutdown();
	}
}
