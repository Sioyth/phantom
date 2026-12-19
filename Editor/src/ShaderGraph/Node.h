#pragma once
#include <vector>
#include <imgui/imgui_internal.h>
#include <glm/glm.hpp>
#include "UniformValue.h"

#include <memory>

// NOTE: nodes are still created with new and handed to GraphContext, which
// deletes them. See docs/ENGINE_REVIEW.md (shader graph section).

namespace Phantom::Editor
{
	class Node;
	class GraphContext;
	struct Graph;

	enum SlotState{ Empty = 0, Connecting, Connected };
	enum SlotType{Input = 0, Output};

	struct Slot
	{
		// _data points at the slot's own value, or at the linked slot's value
		// once connected. _ownedData keeps the slot's own value alive.
		UniformValue* _data = nullptr;
		std::shared_ptr<UniformValue> _ownedData;
		const char* _name = "";
		unsigned int _id = 0;
		Node* _node = nullptr;
		Slot* _linkedSlot = nullptr;

		ImVec2 _center;
		SlotType _type = SlotType::Input;
		SlotState _state = SlotState::Empty;

		Slot() = default;
		Slot(const char* name, unsigned int id, Node* node, SlotType type, DataType datatype) : _name(name) , _id(id), _node(node), _type(type) 
		{
			_ownedData = std::make_shared<UniformValue>();
			_ownedData->SetDataType(datatype);
			_data = _ownedData.get();
		};
	};

	struct Link
	{
		Node* _startNode;
		Node* _endNode;
		Slot* _startSlot;
		Slot* _endSlot; // Target?

		Link(Node* startNode, Node* endNode, Slot* startSlot, Slot* endSlot) : _startNode(startNode), _endNode(endNode), _startSlot(startSlot), _endSlot(endSlot) {}
	};

	enum NodeType { Core = 0, Variable, Custom};

	class Node
	{
		public:
			Node() = default;
			Node(unsigned int id, ImVec2 pos);
			virtual ~Node() = default;
			void AddSlot(const char* name, SlotType type, DataType dataType = DataType::All);
			virtual void Resolve();
			inline unsigned int GetID() { return _id; }

			inline const char* Name() { return _name; };
		protected:
			float _width = 0.0f;
			ImVec2 _size { 0.0f, 0.0f }; // per-node (was a function-static shared by all nodes)
			bool _constant = false;
			Graph* _graph = nullptr; // Change to a better name
			NodeType _type = NodeType::Core;
			ImVec2 _position;
			unsigned int _id = 0;
			unsigned int _guid = 0;
			bool _resolved = false;
			const char* _name = "Node";
			std::vector<Slot> _inputSlots;
			std::vector<Slot> _outputSlots;

			float CalcNodeWidth();
			friend class GraphContext;
	};
}

