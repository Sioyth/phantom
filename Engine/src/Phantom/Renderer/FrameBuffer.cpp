#include "FrameBuffer.h"

#include <utility>
#include <glad/glad.h>

#include "Phantom/Core/Base.h"

namespace Phantom
{
	FrameBuffer::FrameBuffer(unsigned int width, unsigned int height)
	{
		Create(width, height);
	}

	FrameBuffer::~FrameBuffer()
	{
		Release();
	}

	FrameBuffer::FrameBuffer(FrameBuffer&& other) noexcept
		: _id(std::exchange(other._id, 0)),
		  _colorTexture(std::exchange(other._colorTexture, 0)),
		  _depthBuffer(std::exchange(other._depthBuffer, 0)),
		  _width(std::exchange(other._width, 0)),
		  _height(std::exchange(other._height, 0))
	{
	}

	FrameBuffer& FrameBuffer::operator=(FrameBuffer&& other) noexcept
	{
		if (this != &other)
		{
			Release();
			_id = std::exchange(other._id, 0);
			_colorTexture = std::exchange(other._colorTexture, 0);
			_depthBuffer = std::exchange(other._depthBuffer, 0);
			_width = std::exchange(other._width, 0);
			_height = std::exchange(other._height, 0);
		}
		return *this;
	}

	void FrameBuffer::Bind() const
	{
		glBindFramebuffer(GL_FRAMEBUFFER, _id);
		glViewport(0, 0, static_cast<GLsizei>(_width), static_cast<GLsizei>(_height));
	}

	void FrameBuffer::Unbind()
	{
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void FrameBuffer::Resize(unsigned int width, unsigned int height)
	{
		if (width == 0 || height == 0 || (width == _width && height == _height))
			return;
		Create(width, height);
	}

	bool FrameBuffer::Create(unsigned int width, unsigned int height)
	{
		Release();
		_width = width;
		_height = height;

		glGenFramebuffers(1, &_id);
		glBindFramebuffer(GL_FRAMEBUFFER, _id);

		glGenTextures(1, &_colorTexture);
		glBindTexture(GL_TEXTURE_2D, _colorTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, static_cast<GLsizei>(_width), static_cast<GLsizei>(_height), 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, _colorTexture, 0);

		// Depth attachment: without it GL_DEPTH_TEST has nothing to test
		// against and the scene renders in submission order.
		glGenRenderbuffers(1, &_depthBuffer);
		glBindRenderbuffer(GL_RENDERBUFFER, _depthBuffer);
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, static_cast<GLsizei>(_width), static_cast<GLsizei>(_height));
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, _depthBuffer);

		const bool complete = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
		if (!complete)
			PH_LOG_ERROR("Framebuffer %ux%u is incomplete", _width, _height);

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		return complete;
	}

	void FrameBuffer::Release()
	{
		if (_id != 0)
		{
			glDeleteFramebuffers(1, &_id);
			glDeleteTextures(1, &_colorTexture);
			glDeleteRenderbuffers(1, &_depthBuffer);
		}
		_id = _colorTexture = _depthBuffer = 0;
	}
}
