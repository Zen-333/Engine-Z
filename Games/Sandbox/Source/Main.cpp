#include <EngineZ/Core/Log.h>
#include <EngineZ/Platform/Window.h>
#include <EngineZ/Renderer/Renderer.h>
#include <EngineZ/Renderer/Colour.h>

#include <chrono>
#include <thread>

using EngineZ::ELogState;
using EngineZ::Log;

int main()
{

#ifdef NDEBUG
	Log(ELogState::Info, "Build: Release");
#else
	Log(ELogState::Info, "Build: Debug");
#endif

	Log(ELogState::Warning, "Warning Test");
	Log(ELogState::Error, "Error Test");

	EngineZ::Window MainWindow("Sandbox Game", 640, 480);
	EngineZ::Renderer MainRenderer(MainWindow);

	if(!MainRenderer.IsValid())
	{
		return 1;
	}

	while(!MainWindow.ShouldClose())
	{
		MainWindow.PollEvents();
		if(!MainRenderer.BeginFrame({ .R = 11.0f / 255.0f, .G = 111.0f / 255.0f, .B = 1.0f, .A = 1.0f }))
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(16));
		}
		MainRenderer.DrawTestTriangle();
		MainRenderer.EndFrame();
	}
}
