#include <EngineZ/Renderer/Renderer.h>

#include <EngineZ/Core/Log.h>
#include <EngineZ/Renderer/Types/Color.h>
#include <EngineZ/Math/Vector2D.h>

#include <format>

namespace EngineZ
{
	Renderer::Renderer(Window& MainWindow) : m_pDevice(CreateGraphicsDevice(MainWindow))
	{
	}

	bool Renderer::IsValid() const
	{
		return m_pDevice != nullptr;
	}

	bool Renderer::BeginFrame(const Color ClearColor)
	{
		if(m_pDevice == nullptr)
		{
			return false;
		}

		return m_pDevice->BeginFrame(ClearColor);
	}

	void Renderer::EndFrame()
	{
		if(m_pDevice != nullptr)
		{
			m_pDevice->EndFrame();
		}
		m_VerticesToDraw = 0;
	}

	void Renderer::DrawTriangle(Vector2D A, Vector2D B, Vector2D C, Color TriangleColor)
	{
		if(m_pDevice != nullptr)
		{
			if(m_VerticesToDraw + 3 > MAX_VERTICES)
			{
				if(!m_bDidShowVerticesWarning)
				{
					m_bDidShowVerticesWarning = true;
					Log(ELogState::Warning, std::format("Vertex limit of {} reached, extra shapes are skipped", MAX_VERTICES));
				}
				return;
			}
			m_VerticesToDraw += 3;
			m_pDevice->DrawTriangle(A, B, C, TriangleColor);
		}
	}
}
