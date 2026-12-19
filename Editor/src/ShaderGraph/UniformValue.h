#pragma once

#include <memory>
#include <glm/vec3.hpp>

namespace Phantom::Editor
{
	enum DataType { Float, Int, Double, Vec3, All };

	// Type-erased value flowing through the shader graph.
	class UniformValue
	{
		public:
			void SetData(std::shared_ptr<void> data) { _data = std::move(data); }
			std::shared_ptr<void> GetData() const { return _data; }

			// Address of the stored value (nullptr for untyped 'All' slots).
			// Previously this returned the address of the shared_ptr itself, so
			// reads and ImGui edits went into the smart pointer's bytes.
			void* GetDataAddress() const { return _data.get(); }

			DataType GetDataType() const { return _dataType; }
			void SetDataType(DataType dataType)
			{
				_dataType = dataType;
				switch (dataType)
				{
					case DataType::Float:  _data = std::make_shared<float>(0.0f); break;
					case DataType::Int:    _data = std::make_shared<int>(0); break;
					case DataType::Double: _data = std::make_shared<double>(0.0); break;
					case DataType::Vec3:   _data = std::make_shared<glm::vec3>(0.0f); break;
					case DataType::All:    _data.reset(); break;
				}
			}

		private:
			std::shared_ptr<void> _data;
			DataType _dataType = DataType::All;
	};

	template<typename T>
	T* CastTo(void* data)
	{
		return static_cast<T*>(data);
	}
}
