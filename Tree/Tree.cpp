#include <utility>

#include "Tree.h"

#define PARENT first
#define CHILD second

Tree::Tree()
{

}

Tree::~Tree()
{
	clear();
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

void Tree::findItem(char item)
{
	auto pair = std::make_pair<Node*, Node*>(nullptr, nullptr);
	pair.PARENT = nullptr;
	pair.CHILD = m_rootNode;

	if (pair.CHILD == nullptr) {
		return;
	}

	while (pair.CHILD != nullptr) {
		if (item < pair.CHILD->nodeValue) { // ToLeft)
			pair.PARENT = pair.CHILD;
			pair.CHILD = pair.CHILD->m_leftNode;
		}
		break;
	}
}

void Tree::addNode(Node* newNode, Node* rootNode)
{


//	auto rootValue = rootNode->nodeValue;
//	auto newNodeVal = newNode->nodeValue;

	if (newNode->nodeValue < rootNode->nodeValue) { // ToLeft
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

void Tree::clear()
{

}

Tree::Node* Tree::makeNode(char item)
{
	auto node = new Node;

	node->nodeValue = item;
	node->m_leftNode = nullptr;
	node->m_rightNode = nullptr;

	return node;
}
