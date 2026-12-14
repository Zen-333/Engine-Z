#include <EngineZ/Core/Log.h>
#include <EngineZ/Platform/Window.h>
#include <EngineZ/Renderer/Types/Color.h>
#include <EngineZ/Renderer/Renderer.h>
#include <EngineZ/Math/Vector2D.h>

#include <chrono>
#include <thread>

using EngineZ::ELogState;
using EngineZ::Log;
using EngineZ::Color;
using EngineZ::Vector2D;

int main()
{

#ifdef NDEBUG
	Log(ELogState::Info, "Build: Release");
#else
	Log(ELogState::Info, "Build: Debug");
#endif

	EngineZ::Window MainWindow("Sandbox Game", 640, 480);
	if(MainWindow.DidInitializeSuccessfully() == false)
	{
		return 1;
	}

	EngineZ::Renderer MainRenderer(MainWindow);

	if(!MainRenderer.IsValid())
	{
		return 1;
	}

	Vector2D TopVector;
	Vector2D RightVector;
	Vector2D LeftVector;

	Color TriangleColor;

	while(!MainWindow.ShouldClose())
	{
		MainWindow.PollEvents();
		if(!MainRenderer.BeginFrame(EngineZ::COLOR_PURPLE))
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(16));
		}
		MainRenderer.DrawTriangle(TopVector, RightVector, LeftVector, TriangleColor);
		MainRenderer.EndFrame();
	}
}
