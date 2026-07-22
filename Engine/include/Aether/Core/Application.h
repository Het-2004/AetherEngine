#pragma once

namespace Aether {
	class Application
	{
	public:
		Application();
		~Application();
		void Run();

	private:
		void Initialize();
		void Shutdown();
	};
}