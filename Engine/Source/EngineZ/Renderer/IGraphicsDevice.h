#pragma once

#include <EngineZ/Renderer/Types/Color.h>

#include <cstdint>
#include <memory>

namespace EngineZ
{
	class Window;
	class Vector2D;
	struct Color;

	inline constexpr std::uint32_t MAX_VERTICES = 65536;

	class IGraphicsDevice
	{
	public:

		virtual ~IGraphicsDevice() = default;

		/// @return True when there is something to draw into. False when the window is minimised or the frame failed.
		/// @note When this returns false, EndFrame is still safe to call and does nothing.
		[[nodiscard]] virtual bool BeginFrame(const Color ClearColor) = 0;
		virtual void EndFrame() = 0;
		virtual void DrawTriangle(Vector2D A, Vector2D B, Vector2D C, Color TriangleColor) = 0;

	};

	/// @return The device for the chosen backend, or nullptr if it could not be created. The reason is logged.
	[[nodiscard]] std::unique_ptr<IGraphicsDevice> CreateGraphicsDevice(Window& MainWindow);
}
