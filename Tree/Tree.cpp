#include "Tree.h"

Tree::Tree()
{

}

Tree::~Tree()
{

}

void Tree::addItem(char item)
{
	if (contains(item)) {
		return;
	} else {
		auto newNode = makeNode(item);
		if (newNode == nullptr) {
			return;
		} else {
			++m_size;
		}

		if (m_rootNode == nullptr) {
			m_rootNode = newNode;
		} else {
			addNode(newNode, m_rootNode);
		}
	}
}

bool Tree::contains(char item)
{
	return false;
}

void Tree::addNode(Node* newNode, Node* rootNode)
{
	// ToLeft

	auto rootValue = rootNode->nodeValue;
	auto newNodeVal = newNode->nodeValue;

	if (newNode->nodeValue < rootNode->nodeValue) {
		if (rootNode->m_leftNode == nullptr) {
			rootNode->m_leftNode = newNode;
		} else {
			addNode(newNode, rootNode->m_leftNode);
		}
	} else if(rootNode->nodeValue < newNode->nodeValue) { // ToRight
		if (rootNode->m_rightNode == nullptr) {
			rootNode->m_rightNode = newNode;
		} else {
			addNode(newNode, rootNode->m_rightNode);
		}
	} else {
		// Default
	}
}

Tree::Node* Tree::makeNode(char item)
{
	auto node = new Node;

	node->nodeValue = item;
	node->m_leftNode = nullptr;
	node->m_rightNode = nullptr;

	return node;
}
