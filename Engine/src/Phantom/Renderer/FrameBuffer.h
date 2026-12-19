#pragma once

#include <glm/vec2.hpp>

namespace Phantom
{
	// Off-screen render target with a colour texture and a depth/stencil
	// buffer. Owns its GL objects: move-only.
	class FrameBuffer
	{
		public:
			FrameBuffer() = default;
			FrameBuffer(unsigned int width, unsigned int height);
			~FrameBuffer();

			FrameBuffer(const FrameBuffer&) = delete;
			FrameBuffer& operator=(const FrameBuffer&) = delete;
			FrameBuffer(FrameBuffer&& other) noexcept;
			FrameBuffer& operator=(FrameBuffer&& other) noexcept;

			// Binds the target and sets the viewport to its size.
			void Bind() const;
			static void Unbind();

			bool Create(unsigned int width, unsigned int height);
			void Resize(unsigned int width, unsigned int height);
			void Resize(const glm::vec2& size) { Resize(static_cast<unsigned int>(size.x), static_cast<unsigned int>(size.y)); }

			unsigned int ID() const { return _id; }
			unsigned int ColorTexture() const { return _colorTexture; }
			unsigned int Width() const { return _width; }
			unsigned int Height() const { return _height; }
			float AspectRatio() const { return _height == 0 ? 1.0f : static_cast<float>(_width) / static_cast<float>(_height); }

		private:
			void Release();

			unsigned int _id = 0;
			unsigned int _colorTexture = 0;
			unsigned int _depthBuffer = 0;
			unsigned int _width = 0;
			unsigned int _height = 0;
	};
}
