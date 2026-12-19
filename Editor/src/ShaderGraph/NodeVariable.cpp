#include "NodeVariable.h"

namespace Phantom::Editor
{
	NodeVariable::NodeVariable(const char* name, unsigned int id, ImVec2 pos, DataType dataType) : Node(id, pos)
	{
		_id = id;
		_position = pos;
		_name = name;
		_type = NodeType::Variable;
		AddSlot("", SlotType::Output, dataType);
	}
	NodeVariable::NodeVariable(const char* name, unsigned int id, ImVec2 pos, void* data, bool constant, DataType dataType) : Node(id, pos)
	{
		_id = id;
		_position = pos;
		_name = name;
		_type = NodeType::Variable;
		AddSlot("", SlotType::Output, dataType);

		// Non-owning alias: the variable observes external data (e.g. Time) it must
		// not delete. The old owning shared_ptr would delete a static on shutdown.
		_outputSlots[0]._data->SetData(std::shared_ptr<void>(std::shared_ptr<void>(), data));
		_constant = constant;
	}
}