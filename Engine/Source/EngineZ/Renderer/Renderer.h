#pragma once

#include <EngineZ/Renderer/Types/Color.h>
#include <EngineZ/Renderer/IGraphicsDevice.h>

#include <cstdint>
#include <memory>

namespace EngineZ
{
	class Window;
	class Vector2D;
	struct Color;

	class Renderer
	{
	public:

		/// @note If the graphics device cannot be created, the reason is logged and IsValid returns false.
		explicit Renderer(Window& MainWindow);

		/// @return False when the graphics device could not be created. BeginFrame then returns false
		/// and every other Renderer function does nothing.
		[[nodiscard]] bool IsValid() const;

		/// @return True when there is something to draw into.
		/// False when the renderer is not valid, the window is minimised or the frame failed.
		[[nodiscard]] bool BeginFrame(const Color ClearColor);
		void EndFrame();

		/// @note Does nothing when the renderer is not valid. Over MAX_VERTICES in one frame it logs a warning once
		/// and skips the extra triangles.
		void DrawTriangle(Vector2D A, Vector2D B, Vector2D C, Color TriangleColor);

	private:

		std::uint32_t m_VerticesToDraw = 0;
		bool m_bDidShowVerticesWarning = false;

		std::unique_ptr<IGraphicsDevice> m_pDevice;
	};
}
